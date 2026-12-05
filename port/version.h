/*
 * GOWA_cMc_OmniPort -- the version. `gowa.py package` reads it as well, and packages each version once.
 *
 * AR_VERSION is Ascension-R's update version: the upstream project's release number that this tree
 * follows (its sources are ported here, not linked). It keys the shader cache and goes in the problem
 * report. AR_VERSION_RC is what the executable's file properties carry.
 * GOWA_RELEASE_VERSION is THIS project's own release: the one the launcher shows, the one in the window
 * title, and the one release_check.cpp compares against GitHub's releases. v0.1.7.
 */
#ifndef GOWA_CMC_OMNIPORT_VERSION_H
#define GOWA_CMC_OMNIPORT_VERSION_H

#define AR_VERSION    "0.4.0"
#define GOWA_RELEASE_VERSION "0.1.7"
#define AR_VERSION_RC 0,4,0,0  /* for the file's properties: major, minor, patch, and the alpha's number (0: none) */

#endif
