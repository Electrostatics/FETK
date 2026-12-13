# FETK Changelog

## 1.9.4

December 12, 2026

* Reject invalid GAMer OFF face indices before neighbor-list construction to prevent out-of-bounds writes when processing untrusted meshes.
* Fix tetrahedral OFF input stream handling and allocate enough space for all boundary triangles during surface extraction.
* Add sanitizer regressions for OFF parsing, tetrahedral boundary extraction, and neighbor-list construction on a shipped molecular mesh.
* Validate bundled TetGen memory-pool sizes and point/tetrahedron attribute counts before allocation.
* Fix stack buffer overruns in tetrahedral TEC export and add triangle and tetrahedron export regressions.
* Avoid integer overflow when ordering mesh edges during refinement and when computing allocation and copy sizes.
* Declare MALOC's Windows Winsock dependency for consumers using Vio.
* Add a Fedora container build specification and repair legacy build workflow configuration and failure handling.

## 1.9.3

April 27, 2022

* CMake library targets keep track of the interface include directories
* PUNC looks for pre-installed SuperLU before building its own (non-static build only)
* Updated Visual Studio version used in the autmatic build to VS 17 (2022)

## 1.9.2

Jan 21, 2022

* Build empty punc library
* Fixed missing headers from punc

## 1.9.0

Jan 21, 2022

* Added capability for a fully static build
* Apple BLAS for Macs
* Win dependencies v0.4.0
* Install and package CMake module files
* SuperLU built from the SuperLU repo

## 1.8.1

Oct 12, 2021

* Fixed Windows system type
* Added version badge instead of hardcoded version in README.md

## 1.8.0

Sep 27, 2021

* Added missing file `mc.h` to `mc/base`
* Windows dependencies now extracted from Electrostatics/cache repo
* Add -fPIC compile flag
* Switch Windows build to 32-bit (x86)
* Enable PUNC, GAMER, and MC in the Windows build
* Fix Windows compatibility issues in PUNC
    * `access()` from `unistd.h` replaced by `_access()` from `io.h` in Windows
    * Added check for `_WIN32` in some preprocessor logic
    * Fixed redefinition of `isatty()`
    * Deconflict use of `complex` in `f2c` by replacing `complex` typedef with `realcomplex`

## 1.7.0

Sep 3, 2021

* Fixed install directories for include files

## 1.6.0

Aug 4, 2021

* Separated Release and Build workflows, and automated tag creation
* Automated build and release on GitHub Actions
* Platforms supported: Ubuntu, MacOS, Windows

## 1.5
 (12/07/2010): 

Added preliminary python wrapping via swig and autoconf.

## 1.4 (08/11/2010): 

Applied more SMOL patches (more data passed to PDE obj).

## 1.3
 (08/02/2010): 

Applied some SMOL patches (two more fields in TT struct).

## 1.2
 (07/20/2010): 

Applied some build patches contributed by downloaders.

## 1.1 
(07/13/2010): 

Minor fixes, mostly to address Doxygen warning messages.

## 1.0 
(06/28/2010): 

Initial public release.
