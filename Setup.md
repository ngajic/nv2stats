# nv2stats — Build Setup Guide

## Prerequisites

This project depends on two shared libraries:

- **SQLite3**
- **zlib**

Setup differs per platform. Follow the section for your OS.

## Redacted URLs

Source code is missing URLs necessary for tool to work. They are redacted behind macros as to not be easily available on the web. You can obtain info on this URLs by contacting community on Discord server dedicated for this awesome platformer franchise.
They are provided through CMake interface as given below, when project is configured using CMake variables `NV2_HS_URL` and `NV2_DEMO_URL`.

---

## Linux

### 1. Install dependencies

**Debian / Ubuntu:**
```bash
sudo apt install libsqlite3-dev zlib1g-dev
```

**Fedora:**
```bash
sudo dnf install sqlite-devel zlib-devel
```

### 2. Build

```bash
cmake -S . -B build -DNV2_HS_URL=example.com/scores -DNV2_DEMO_URL=example.com/demos
cmake --build build
```

The executable will be at `build/nv2stats`.

---

## Windows

### 1. Install vcpkg

If you don't have vcpkg yet:

```bash
git clone https://github.com/microsoft/vcpkg
./vcpkg/bootstrap-vcpkg.bat
```

### 2. Install dependencies

We use the `x64-windows` triplet to get shared (`.dll`) versions of the libraries:

```bash
./vcpkg/vcpkg install sqlite3:x64-windows zlib:x64-windows
```

### 3. Build

Pass the vcpkg toolchain file to CMake so it knows where to find the installed libraries:

```bash
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=<path_to_vcpkg_repo_root>/scripts/buildsystems/vcpkg.cmake  -DNV2_HS_URL=example.com/scores -DNV2_DEMO_URL=example.com/demos
cmake --build build
```

> **Note:** Replace `<path_to_vcpkg_repo_root>` with the actual path where you cloned vcpkg.

The executable and the required `.dll` files will be placed together in the build output directory automatically.

## Highscore database

This tool works with a highscore database, called `highscores.db`, that needs to exist beforehand.

When starting anew you can create it yourself:

```bash
./nv2stats -c
```

or if you have obtained older one before, then you are all set!

Idea behind this tool is producing timeline data for various charts, hence idea is keeping single highscore file for a day.
Way one could use it for everyday work is when you need some statistical information for current highscores **at the end of the day**:

```bash
$ ./nv2stats --dm # Download current highscores and keep it in .hs2 file named after current date in YYYYMMDD.hs2 format
$ ./nv2stats -i *.hs2 # Insert data to database. We assume single .hs2 file is present here.
$ ./nv2stats --top10 <player> # Number of leaderboards <player> is present on.
$ rm *.hs2 # Remove that highscore file, or move it elsewhere, not to polute directory for next use.
```