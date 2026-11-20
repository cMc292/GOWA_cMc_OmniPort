/*
 * GOWA_cMc_OmniPort -- asking GitHub for a newer release of this project.
 *
 * This is deliberately separate from update_check.cpp: that one follows the
 * Ascension-R base project. This one follows cMc292/GOWA_cMc_OmniPort and
 * compares against GOWA_RELEASE_VERSION, so a v0.1.x release of this project
 * is offered without confusing it with the upstream version.
 */
#include "release_check.h"
#include "version.h"
#include "ps3emu/ps3_settings.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winhttp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <string>

#pragma comment(lib, "winhttp.lib")

static const long long k_every = 6 * 3600;
static const size_t k_most = 8u << 20;

static HANDLE s_thread;
static HWND s_hwnd;
static UINT s_msg;
static void* volatile s_request;
static UpdateRelease s_found;

static std::string release_cache_path(void)
{
    const char* sp = ps3_settings_path();
    std::string p = sp ? sp : "";
    const size_t slash = p.find_last_of("/\\");
    return (slash == std::string::npos ? std::string() : p.substr(0, slash + 1)) + "release_check.txt";
}

struct Cache {
    long long checked;
    UpdateRelease latest;
    char dismissed[48];
};

static void cache_read(Cache* c)
{
    memset(c, 0, sizeof *c);
    FILE* f = fopen(release_cache_path().c_str(), "r");
    if (!f) return;
    char line[512];
    while (fgets(line, sizeof line, f)) {
        char a[64], b[300];
        long long t;
        if (sscanf(line, "checked %lld", &t) == 1) c->checked = t;
        else if (sscanf(line, "latest %47s %255s", a, b) == 2) {
            snprintf(c->latest.tag, sizeof c->latest.tag, "%s", a);
            snprintf(c->latest.url, sizeof c->latest.url, "%s", b);
        } else if (sscanf(line, "dismissed %47s", a) == 1) snprintf(c->dismissed, sizeof c->dismissed, "%s", a);
    }
    fclose(f);
}

static void cache_write(const Cache& c)
{
    const std::string p = release_cache_path(), tmp = p + ".tmp";
    FILE* f = fopen(tmp.c_str(), "w");
    if (!f) return;
    fprintf(f, "checked %lld\n", c.checked);
    if (c.latest.tag[0]) fprintf(f, "latest %s %s\n", c.latest.tag, c.latest.url);
    if (c.dismissed[0]) fprintf(f, "dismissed %s\n", c.dismissed);
    const int ok = !ferror(f);
    if (fclose(f) || !ok || !MoveFileExA(tmp.c_str(), p.c_str(), MOVEFILE_REPLACE_EXISTING)) DeleteFileA(tmp.c_str());
}

static int still_newer(const UpdateRelease& r)
{
    ArVersion v, cur;
    return r.tag[0] && update_version_parse(r.tag, &v) && update_version_parse(GOWA_RELEASE_VERSION, &cur) &&
           update_version_cmp(v, cur) > 0 && !strncmp(r.url, RELEASE_PAGE_PREFIX, sizeof RELEASE_PAGE_PREFIX - 1);
}

static int read_file(const char* path, std::string& out)
{
    FILE* f = fopen(path, "rb");
    if (!f) return 0;
    char buf[65536];
    size_t got;
    while ((got = fread(buf, 1, sizeof buf, f)) > 0 && out.size() < k_most) out.append(buf, got);
    fclose(f);
    return out.size() < k_most;
}

static int fetch(std::string& out)
{
    wchar_t agent[64];
    swprintf(agent, 64, L"GOWA-cMc/%hs", GOWA_RELEASE_VERSION);
    HINTERNET ses = WinHttpOpen(agent, WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!ses) return 0;
    WinHttpSetTimeouts(ses, 5000, 5000, 5000, 5000);
    HINTERNET con = WinHttpConnect(ses, L"api.github.com", INTERNET_DEFAULT_HTTPS_PORT, 0);
    HINTERNET req = con ? WinHttpOpenRequest(con, L"GET", L"/repos/cMc292/GOWA_cMc_OmniPort/releases?per_page=30", NULL,
                                             WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE)
                        : NULL;
    int ok = 0;
    if (req) {
        InterlockedExchangePointer(&s_request, req);
        DWORD status = 0, size = sizeof status;
        if (WinHttpSendRequest(req, L"Accept: application/vnd.github+json\r\nX-GitHub-Api-Version: 2022-11-28\r\n",
                               (DWORD)-1L, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
            WinHttpReceiveResponse(req, NULL) &&
            WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX,
                                &status, &size, WINHTTP_NO_HEADER_INDEX) &&
            status == 200) {
            ok = 1;
            for (;;) {
                DWORD ready = 0, got = 0;
                if (!WinHttpQueryDataAvailable(req, &ready)) { ok = 0; break; }
                if (!ready) break;
                if (out.size() + ready > k_most) { ok = 0; break; }
                const size_t at = out.size();
                out.resize(at + ready);
                if (!WinHttpReadData(req, &out[at], ready, &got)) { ok = 0; break; }
                out.resize(at + got);
            }
        }
        if (InterlockedExchangePointer(&s_request, NULL)) WinHttpCloseHandle(req);
        else ok = 0;
    }
    if (con) WinHttpCloseHandle(con);
    WinHttpCloseHandle(ses);
    return ok;
}

static DWORD WINAPI check_thread(void*)
{
    std::string body;
    const char* feed = getenv("GOWA_RELEASE_FEED");
    const int got = feed && *feed ? read_file(feed, body) : fetch(body);
    UpdateRelease r = {};
    const int st = got ? update_pick_for(body.data(), body.size(), GOWA_RELEASE_VERSION, RELEASE_PAGE_PREFIX, &r) : -1;
    s_found = r;
    PostMessageA(s_hwnd, s_msg, (WPARAM)(st + 1), 0);
    return 0;
}

void release_check_begin(void* hwnd, unsigned msg, UpdateState* st)
{
    memset(st, 0, sizeof *st);
    Cache c;
    cache_read(&c);
    if (still_newer(c.latest)) {
        st->known = 1;
        st->rel = c.latest;
    }
    snprintf(st->dismissed, sizeof st->dismissed, "%s", c.dismissed);
    const char* feed = getenv("GOWA_RELEASE_FEED");
    const long long now = (long long)time(NULL);
    if (!(feed && *feed) && c.checked <= now && now - c.checked < k_every) return;
    if (s_thread) return;
    s_hwnd = (HWND)hwnd;
    s_msg = msg;
    s_thread = CreateThread(NULL, 0, check_thread, NULL, 0, NULL);
}

void release_check_done(UpdateState* st, unsigned long long wparam)
{
    if (s_thread) {
        WaitForSingleObject(s_thread, INFINITE);
        CloseHandle(s_thread);
        s_thread = NULL;
    }
    const int status = (int)wparam - 1;
    if (status < 0) return;
    st->known = status == 1;
    if (st->known) st->rel = s_found;
    Cache c;
    cache_read(&c);
    c.checked = (long long)time(NULL);
    if (st->known) c.latest = st->rel;
    else memset(&c.latest, 0, sizeof c.latest);
    snprintf(c.dismissed, sizeof c.dismissed, "%s", st->dismissed);
    cache_write(c);
}

void release_check_dismiss(UpdateState* st)
{
    snprintf(st->dismissed, sizeof st->dismissed, "%s", st->rel.tag);
    Cache c;
    cache_read(&c);
    snprintf(c.dismissed, sizeof c.dismissed, "%s", st->dismissed);
    cache_write(c);
}

void release_check_end(void)
{
    if (!s_thread) return;
    if (void* r = InterlockedExchangePointer(&s_request, NULL)) WinHttpCloseHandle(r);
    WaitForSingleObject(s_thread, 3000);
    CloseHandle(s_thread);
    s_thread = NULL;
}
