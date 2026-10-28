# PuTTY++

#### Current features:

- Full knowledge of PuTTY 0.85
- Multiple terminal sessions in single frame window.
  No background PuTTY processes, no window embedding.
  Everything is handled by single process.
- Signal incoming data for non-visible terminal sessions.
- Prevent accidental paste of big clipboard data containing multi-line text.
- Embedded `pterm` as ConPTY backend.
  The executable set in `Connection/ConPTY/Command` will be started and
  its I/O redirected from/to the terminal. Default is the cmd.exe.
  (If PuTTY++ is 32bit, use `c:\Windows\Sysnative\` instead of `c:\Windows\System32\` to reach all 64bit system executables)
- Embedded `psftp` as SFTP backend.
  Supports arbitrary codepage for remote file names.
  The codepage set in `Window/Translate/Remote character set` will be used to translate remote
  filenames from/to unicode. Default is UTF-8.
- Find in terminal buffer.
  Case insensitive search supports unicode characters using simple (single-character) case mapping.
  No composite-character and language-specific mapping are done.
- Simultaneously visible sessions in the frame window by splitting into arbitrary pane layout.
  Grab the tab of a session, drag over a terminal window to specify how to split and release to create a new pane.
  Sessions can be moved among existing panes.
  Panes can be merged together along the splits.

#### Build:

This readme describes steps with MinGW-w64 in Cygwin environment.
Based on this and the original cmake files you can adapt for other environments.

1. Install the `cmake`, `make`, `git` and `mingw64-<your arch>-gcc-core` Cygwin packages.
2. Download PuTTY 0.85 source from [https://the.earth.li/~sgtatham/putty/0.85/putty-0.85.tar.gz](https://the.earth.li/~sgtatham/putty/0.85/putty-0.85.tar.gz)
   or through the release page [https://www.chiark.greenend.org.uk/~sgtatham/putty/releases/0.85.html](https://www.chiark.greenend.org.uk/~sgtatham/putty/releases/0.85.html)
3. Extract it into same folder as this readme file.
   A new folder name `putty-0.85` should appear with the original PuTTY 0.85 source inside.
4. Remove some files from the putty-0.85 folder, call:
   `rm putty-0.85/windows/version.rc2
 putty-0.85/windows/win-gui-seat.h`
5. Apply a small patch on the putty-0.85 folder, call:
   `sed -i 's/static void set_erase_char(/static void set_erase_char_original(/' putty-0.85/terminal/terminal.c`
6. `cd windows`
7. `make -f Makefile.mgw TOOLPATH=<your arch>-w64-mingw32- putty++.exe`

#### Build and run unit tests:

In some folders there is unit test for the given component:

- `sftptest` in `windows/sftp/test`
- `findtest` in `windows/find/test`
- `frametest` in `windows/test`

To build and run them:

1. Install the `gdb` Cygwin package.
2. `cd windows/<...>/test`
3. `make -f Makefile.mgw TOOLPATH=i686-w64-mingw32- <testname>.exe`
4. `./<testname>.exe`
5. `../../memleak/memleak.sh <testname>.exe` (adjust the relative path to `memleak` as needed)

The `memleak.sh` is a memory-leak checker. It uses GDB to intercept calls to `malloc`, `calloc`, `realloc`, and `free` in `msvcrt.dll`.
It reports allocation IDs that were never freed (leaks) and addresses of `free` calls with no matching allocation (unmatched frees).
To see call stacks, look up those IDs and addresses in the generated `memleak.out` file.

Using GDB for memory-leak detection is a simple way, but quite fragile.
Need to know where the `malloc`, `calloc`, `realloc` functions return, but unfortunately this depends on the exact version of `msvcrt.dll`.
This means most probably the `memleak.gdb` gdb script won't work out of the box for you.
You need to find the offset of `ret` instruction in `malloc`, `calloc`, `realloc` using the disassembly feature of GDB and update the `memleak.gdb` accordingly.
The special test `gdbtest` in `windows/memleak` is to check if the offsets are correct. If they are, the lines marked by comments in `gdbtest.c` appear in `memleak.out`.

Currently `memleak.gdb` supports only i686 architecture, not x86_64.
