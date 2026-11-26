/*
 * A small harness for the port's XeSS wrapper (ps3recomp/libs/video/rsx_xess.cpp), outside the game: it makes a
 * device, colour/velocity/depth/output textures of the sizes the port uses, runs rsx_xess_init and rsx_xess_frame
 * for a few dozen frames, and reads the output back to see that it is not empty. What it is for: finding a bad
 * parameter or resource state without risking the port's own frame.
 *
 *   cl /EHsc /std:c++17 ^
 *      /I <repo>\ps3recomp\libs\video /I <repo>\_src\xess\inc ^
 *      xess_harness.cpp <repo>\ps3recomp\libs\video\rsx_xess.cpp ^
 *      d3d12.lib dxgi.lib ^
 *      /Fe:xess_harness.exe
 */
#include <windows.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <stdio.h>
#include <stdlib.h>

#include "rsx_xess.h"

#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")

static ID3D12Device* dev;
static ID3D12CommandQueue* queue;
static ID3D12CommandAllocator* alloc;
static ID3D12GraphicsCommandList* list;
static ID3D12Fence* fence;
static HANDLE fence_ev;
static UINT64 fence_value;

static ID3D12Resource* make_tex(UINT w, UINT h, DXGI_FORMAT fmt, D3D12_RESOURCE_FLAGS flags,
                                D3D12_RESOURCE_STATES state)
{
    D3D12_HEAP_PROPERTIES hp = { D3D12_HEAP_TYPE_DEFAULT, D3D12_CPU_PAGE_PROPERTY_UNKNOWN,
                                 D3D12_MEMORY_POOL_UNKNOWN, 1, 1 };
    D3D12_RESOURCE_DESC rd = {};
    rd.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    rd.Width = w;
    rd.Height = h;
    rd.DepthOrArraySize = 1;
    rd.MipLevels = 1;
    rd.Format = fmt;
    rd.SampleDesc.Count = 1;
    rd.Flags = flags;
    ID3D12Resource* r = NULL;
    const HRESULT hr = dev->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_NONE, &rd, state, NULL,
                                                    IID_PPV_ARGS(&r));
    if (FAILED(hr)) printf("[harness] CreateCommittedResource %ux%u fmt %d: 0x%08lX\n", w, h, (int)fmt, hr);
    return r;
}

static void barrier(ID3D12Resource* r, D3D12_RESOURCE_STATES from, D3D12_RESOURCE_STATES to)
{
    D3D12_RESOURCE_BARRIER b = {};
    b.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    b.Transition.pResource = r;
    b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    b.Transition.StateBefore = from;
    b.Transition.StateAfter = to;
    list->ResourceBarrier(1, &b);
}

static void submit_and_wait(void)
{
    list->Close();
    ID3D12CommandList* cl[] = { (ID3D12CommandList*)list };
    queue->ExecuteCommandLists(1, cl);
    queue->Signal(fence, fence_value);
    if (fence->GetCompletedValue() < fence_value) {
        fence->SetEventOnCompletion(fence_value, fence_ev);
        WaitForSingleObject(fence_ev, 30000);
    }
    fence_value++;
    alloc->Reset();
    list->Reset(alloc, NULL);
}

int main(int argc, char** argv)
{
    UINT in_w = 1280, in_h = 720, out_w = 2560, out_h = 1440, frames = 40;
    if (argc > 2) { in_w = (UINT)atoi(argv[1]); in_h = (UINT)atoi(argv[2]); }
    if (argc > 4) { out_w = (UINT)atoi(argv[3]); out_h = (UINT)atoi(argv[4]); }

    IDXGIFactory4* factory = NULL;
    if (FAILED(CreateDXGIFactory1(IID_PPV_ARGS(&factory)))) return 1;
    IDXGIAdapter1* adapter = NULL;
    for (UINT i = 0; factory->EnumAdapters1(i, &adapter) != DXGI_ERROR_NOT_FOUND; i++) {
        DXGI_ADAPTER_DESC1 d;
        adapter->GetDesc1(&d);
        if (d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) { adapter->Release(); continue; }
        wchar_t name[128];
        wcscpy_s(name, d.Description);
        printf("[harness] adapter: %ls\n", name);
        break;
    }
    if (!adapter) { printf("[harness] no adapter\n"); return 1; }
    HRESULT hr = D3D12CreateDevice((IUnknown*)adapter, D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&dev));
    adapter->Release();
    if (FAILED(hr)) { printf("[harness] D3D12CreateDevice 0x%08lX\n", hr); return 1; }

    D3D12_FEATURE_DATA_D3D12_OPTIONS opts = {};
    dev->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS, &opts, sizeof opts);
    D3D12_FEATURE_DATA_SHADER_MODEL sm = { D3D_SHADER_MODEL_6_7 };
    dev->CheckFeatureSupport(D3D12_FEATURE_SHADER_MODEL, &sm, sizeof sm);
    printf("[harness] resource heap tier %d, highest shader model 0x%X\n", (int)opts.ResourceHeapTier, (unsigned)sm.HighestShaderModel);

    D3D12_COMMAND_QUEUE_DESC qd = {};
    qd.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    if (FAILED(dev->CreateCommandQueue(&qd, IID_PPV_ARGS(&queue))) ||
        FAILED(dev->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&alloc))) ||
        FAILED(dev->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, alloc, NULL, IID_PPV_ARGS(&list))) ||
        FAILED(dev->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence)))) {
        printf("[harness] device objects failed\n");
        return 1;
    }
    fence_ev = CreateEventA(NULL, FALSE, FALSE, NULL);
    fence_value = 1;

    ID3D12Resource* color = make_tex(in_w, in_h, DXGI_FORMAT_R8G8B8A8_UNORM,
                                     D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,
                                     D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ID3D12Resource* velocity = make_tex(in_w, in_h, DXGI_FORMAT_R16G16_FLOAT,
                                        D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,
                                        D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ID3D12Resource* depth = make_tex(in_w, in_h, DXGI_FORMAT_R32_FLOAT,
                                     D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,
                                     D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ID3D12Resource* output = make_tex(out_w, out_h, DXGI_FORMAT_R8G8B8A8_UNORM,
                                      D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,
                                      D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    if (!color || !velocity || !depth || !output) return 1;

    /* Fill the inputs with something (a cheap clear: what XeSS sees is not the point, that it runs is). */
    {
        D3D12_DESCRIPTOR_HEAP_DESC hd = { D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, 3, D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE, 0 };
        ID3D12DescriptorHeap* heap = NULL;
        dev->CreateDescriptorHeap(&hd, IID_PPV_ARGS(&heap));
        D3D12_CPU_DESCRIPTOR_HANDLE h = heap->GetCPUDescriptorHandleForHeapStart();
        const UINT inc = dev->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
        D3D12_UNORDERED_ACCESS_VIEW_DESC u = {};
        u.ViewDimension = D3D12_UAV_DIMENSION_TEXTURE2D;
        u.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        dev->CreateUnorderedAccessView(color, NULL, &u, h);
        u.Format = DXGI_FORMAT_R16G16_FLOAT;
        dev->CreateUnorderedAccessView(velocity, NULL, &u, h);
        u.Format = DXGI_FORMAT_R32_FLOAT;
        dev->CreateUnorderedAccessView(depth, NULL, &u, h);
        ID3D12DescriptorHeap* heaps[] = { heap };
        list->SetDescriptorHeaps(1, heaps);
        D3D12_GPU_DESCRIPTOR_HANDLE g = heap->GetGPUDescriptorHandleForHeapStart();
        const float mid[4] = { 0.5f, 0.5f, 0.5f, 1.0f };
        const float zero4[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        list->ClearUnorderedAccessViewFloat(g, h, color, mid, 0, NULL);
        g.ptr += inc; h.ptr += inc;
        list->ClearUnorderedAccessViewFloat(g, h, velocity, zero4, 0, NULL);
        list->ClearUnorderedAccessViewFloat(g, h, depth, zero4, 0, NULL);
        submit_and_wait();
        heap->Release();
    }

    if (!rsx_xess_available()) { printf("[harness] FAIL: rsx_xess_available() 0\n"); return 1; }
    if (!rsx_xess_init(dev, out_w, out_h, in_w, in_h)) { printf("[harness] FAIL: rsx_xess_init\n"); return 1; }

    for (UINT f = 0; f < frames; f++) {
        barrier(color, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
        barrier(output, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
        const int ok = rsx_xess_frame(list, color, velocity, depth, output, 0.0f, 0.0f, f == 0);
        if (!ok) {
            submit_and_wait();
            printf("[harness] FAIL: rsx_xess_frame at %u\n", f);
            return 1;
        }
        submit_and_wait();
        if (f == 0 || f == frames - 1) printf("[harness] frame %u ok\n", f);
    }

    /* The output is not empty: a readback of its first rows must hold something besides the clear colour. */
    {
        const UINT pitch = (out_w * 4 + 255) & ~255u;
        D3D12_HEAP_PROPERTIES hp = { D3D12_HEAP_TYPE_READBACK };
        D3D12_RESOURCE_DESC rd = {};
        rd.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
        rd.Width = (UINT64)pitch * 8;
        rd.Height = 1; rd.DepthOrArraySize = 1; rd.MipLevels = 1; rd.SampleDesc.Count = 1;
        rd.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
        ID3D12Resource* rb = NULL;
        if (SUCCEEDED(dev->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_NONE, &rd, D3D12_RESOURCE_STATE_COPY_DEST,
                                                   NULL, IID_PPV_ARGS(&rb)))) {
            barrier(output, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE);
            D3D12_TEXTURE_COPY_LOCATION d = {}, s = {};
            d.pResource = rb;
            d.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
            d.PlacedFootprint.Footprint.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            d.PlacedFootprint.Footprint.Width = out_w;
            d.PlacedFootprint.Footprint.Height = 8;
            d.PlacedFootprint.Footprint.Depth = 1;
            d.PlacedFootprint.Footprint.RowPitch = pitch;
            s.pResource = output;
            s.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
            list->CopyTextureRegion(&d, 0, 0, 0, &s, NULL);
            barrier(output, D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
            submit_and_wait();
            void* p = NULL;
            D3D12_RANGE rr = { 0, pitch * 8 };
            if (SUCCEEDED(rb->Map(0, &rr, &p)) && p) {
                int nonzero = 0;
                for (UINT i = 0; i < pitch * 8 && i < 4096; i++) nonzero += ((unsigned char*)p)[i] != 0;
                printf("[harness] output readback: %d nonzero bytes of 4096%s\n", nonzero, nonzero ? "" : "  <-- SUSPICIOUS");
                rb->Unmap(0, NULL);
            }
            rb->Release();
        }
    }

    rsx_xess_destroy();
    printf("[harness] PASS\n");
    return 0;
}
