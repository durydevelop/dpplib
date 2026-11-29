# dpplib (CPP library that does what other libraries don't)

dpplib is a C++ helper library that simplifies common operations not provided directly by the standard library, including recursive file searches, CSV and string handling, logging, preferences, networking and Qt integration.

In my programmer's life, I often need to write my own libraries to do something more or less complex that STL didn't in an easy way.
For example, to find files or directory you need to handle manually recursive, search filter, case sensitive and other logic depends of kind of search, for that, I create a few set of functions that can search, filter in name, filter in extension, recursive, select files of folder, set callback for progress, and return directly the result as list, all in only one api call.
So, dpplib is an extension to STL that helps to simplify use of base classes, containers ecc.

## Requirements

- CMake 3.28 or newer
- A C++20 compiler
- Boost 1.74 or newer (not required for Emscripten builds)
- Optional: Qt 5 or Qt 6
- Optional: Doxygen, for generating API documentation

The project is built with CMake and can produce static or shared libraries.

## Features

- Windows, Linux and Emscripten/Wasm support
- Static or shared library builds
- Optional Qt 5/Qt 6 extension modules
- Optional REST, UDP and URI networking modules
- CMake package export and install support
- Doxygen documentation support

## Base modules

| Name | Use | Notes |
| ---- | --- | ----- |
| DChrono | Time formatting and conversion functions | |
| DCsv | Read CSV strings and files and convert fields to vectors | Can be used as a standalone library |
| DLog | Create formatted logs with color support, log levels, and file retention | Can be used as a standalone library |
| DPath | List, copy, move, count and delete files or folders recursively, with name and extension filters | |
| DPathWatcher | Monitor files or folders for changes in synchronous or asynchronous mode | |
| DPreferences | Store preferences as a tree in a JSON file | |
| DSettings | Store application data paths, station information and status | |
| DShell | Start processes synchronously or asynchronously and shut down a machine | Qt extension |
| DString | String trimming, cutting, comparison, conversion and formatting | |
| DStringGrid | Manipulate string matrices with rows, columns and cells | |
| DSyncFile | Synchronize files using their last-write dates | |
| DSyncWatcher | Automatically synchronize a list of file pairs in a background thread | |
| DTree | Represent and manipulate a tree with primitive or string fields | Loads and saves JSON |
| DUTF8String | UTF-8-aware string utilities | |
| DUpdate | Handle application updates and repository-based upgrades | Folder repositories are currently supported |
| DValue | Store lists of string values used as return values | |
| DVector | Split and join vectors and manipulate maps and duplicate values | |
| DWindow | Store and restore GUI window position and size | |

## Network modules

| Name | Use | Notes |
| ---- | --- | ----- |
| DNetwork | Network utilities, including `GetHostName()` | |
| DRESTClient | Create and use a REST client | |
| DUdpServer | Create an UDP server | |
| DUri | Encode, decode, extract, compose and validate URIs | |

Networking modules are disabled for Emscripten builds and can be disabled explicitly with `dpplib_BUILD_NET=OFF`.

## Qt modules

| Name | Use |
| ---- | --- |
| DFormLog | Dialog implementation that extends `DLog` with a viewer |
| DQApp | Qt application helpers |
| DQCheckBoxDelegate | Item delegate that adds a checkbox |
| DQLabel | Label with double-click support |
| DQProcess | Process handling with multiple instances and callback support |
| DQProgressBar | Progress bar with step handling |
| DQProgressBarDelegate | Item delegate that adds a progress bar |
| DQShell | `DShell` extension based on `QProcess` |
| DQSpinnerWidget | Rotating spinner widget |
| DQSpinnerWidgetDelegate | Item delegate that adds a spinner widget |
| DQWidget | Helpers for layouts and tab widgets |
| DQWindow | Helpers for dialogs and window position and size |
| DSplashScreen | Splash screen with progress bar support |

Qt modules are enabled automatically when Qt 5 or Qt 6 is found. Disable them with `dpplib_BUILD_QT=OFF`.

## Build

Install Boost and, if needed, Qt 5 or Qt 6.

From the repository root:

```sh
cmake -S . -B build
cmake --build build --parallel
```

To build a shared library:

```sh
cmake -S . -B build -Ddpplib_BUILD_SHARED_LIBS=ON
cmake --build build --parallel
```

To build and run the test suite:

```sh
cmake -S . -B build -Ddpplib_BUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

You can also open `CMakeLists.txt` in Qt Creator.

## Add dpplib to another CMake project

From a local checkout:

```cmake
add_subdirectory(path/to/dpplib)
target_link_libraries(my_application PRIVATE dpplib::dpplib)
```

After installing dpplib:

```cmake
find_package(dpplib CONFIG REQUIRED)
target_link_libraries(my_application PRIVATE dpplib::dpplib)
```
