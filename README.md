# C: From the Inside Out — Companion Source Code

Official source code for **C: From the Inside Out (Portable ISO C17 Edition)** by Divyesh Dixit.

**Repository:** <https://github.com/divyeshdixit/c-from-inside-out>

## Getting the code

Download it with **Code → Download ZIP** on the GitHub page, or clone it:

```bash
git clone https://github.com/divyeshdixit/c-from-inside-out.git
cd c-from-inside-out
```

Every listing in the book is here, organised by chapter and named after its listing number, so
**Listing 9.2** in the book is `chapter-09/listing_9_2.c`. The canteen project files keep the names
the book uses (`canteen_v1.c` … `canteen_v15.c`, then the multi-file projects in Chapters 16–18).

## What you need

- A C compiler that supports C17: **gcc 8+** or **clang 7+**.
- `make` for the multi-file projects in Chapters 16–18.
- For `make test` (AddressSanitizer + UndefinedBehaviorSanitizer): **Linux, macOS or WSL**.

| System | Easiest setup |
|---|---|
| Linux | `sudo apt install build-essential` (or your distribution's equivalent) |
| macOS | `xcode-select --install` (installs clang; `gcc` runs clang) |
| Windows | [MSYS2](https://www.msys2.org/) (UCRT64 shell: `pacman -S mingw-w64-ucrt-x86_64-gcc make`) or WSL. Sanitizers are not available in MSYS2, so use WSL for `make test`. |

## Compiling a single-file program

Open a terminal **inside the chapter folder** and compile with the same strict flags the book uses:

```bash
cd chapter-09
gcc -std=c17 -Wall -Wextra -Werror canteen_v9.c -o canteen_v9
./canteen_v9
```

From Chapter 4 onward, programs use the book's input helper `canteen_io.h`. A copy sits next to every
program that needs it, so the command above works unchanged. All copies are identical (the full
header is explained in Chapter 12).

## Building the multi-file projects (Chapters 16–18)

```bash
cd chapter-18/canteen_pro_v18
make            # debug build with -g
make test       # unit tests with AddressSanitizer + UBSan (Linux, macOS, WSL)
make release    # optimised -O2 build -> ./canteen_release
./canteen festival.txt
make clean
```

## Folder layout

```
chapter-NN/            complete programs you can compile and run
chapter-NN/labs/       Debugging Laboratory listings: deliberately buggy, by design
chapter-NN/snippets/   fragments from the book that are not complete programs
chapter-16/canteen_v16/       modular project (Chapter 16)
chapter-17/canteen_v17/       same project + unit tests (Chapter 17)
chapter-18/canteen_pro_v18/   Canteen Pro v18.0 capstone (Chapter 18)
scripts/check_all.sh   compiles and tests everything (used by the automatic build check)
```

**Debugging labs** are meant to be broken. Some refuse to compile, others compile and then misbehave,
exactly as the book describes. Diagnose them before you look at the book's findings.

## Notes

- **Windows console output.** A few programs print an em dash (—). If it shows up as strange characters
  in the Windows console, run `chcp 65001` first to switch the console to UTF-8.
- **Data files.** Chapters 15–18 create `menu.txt` and `sales.txt` in the folder you run them from.
- **Check everything at once:** `bash scripts/check_all.sh` (add `--no-sanitize` on Windows/MSYS2).

## Listing index


### Chapter 1 — What Is Programming?

| Listing | Title | File | Type |
|---|---|---|---|
| 1.1 | hello.c | [`chapter-01/hello.c`](chapter-01/hello.c) | Program |
| 1.2 | canteen_v1.c | [`chapter-01/canteen_v1.c`](chapter-01/canteen_v1.c) | Program |

### Chapter 2 — A Machine That Remembers

| Listing | Title | File | Type |
|---|---|---|---|
| 2.1 | Kabir's First Attempt (Hard-Coded Text) | [`chapter-02/listing_2_1.c`](chapter-02/listing_2_1.c) | Program |
| 2.2 | Declaring, Initializing, and Printing an Integer Variable | [`chapter-02/listing_2_2.c`](chapter-02/listing_2_2.c) | Program |
| 2.3 | Before-and-After State During Variable Copying | [`chapter-02/listing_2_3.c`](chapter-02/listing_2_3.c) | Program |
| 2.4 | Trace Multiple Variables Together | [`chapter-02/listing_2_4.c`](chapter-02/listing_2_4.c) | Program |
| 2.5 | Spot All Three Defects | [`chapter-02/labs/listing_2_5.c`](chapter-02/labs/listing_2_5.c) | Debugging lab |
| 2.6 | canteen_v2.c | [`chapter-02/canteen_v2.c`](chapter-02/canteen_v2.c) | Program |

### Chapter 3 — The World's Fastest Calculator

| Listing | Title | File | Type |
|---|---|---|---|
| 3.1 | Quotient (/) and Remainder (%) Always Satisfy (a / b) * b + (a % b) == a | [`chapter-03/listing_3_1.c`](chapter-03/listing_3_1.c) | Program |
| 3.2 | Fixing Premature Integer Division Truncation | [`chapter-03/snippets/listing_3_2.c`](chapter-03/snippets/listing_3_2.c) | Snippet |
| 3.3 | canteen_v3.c (Zero Vanishing Rupees) | [`chapter-03/canteen_v3.c`](chapter-03/canteen_v3.c) | Program |

### Chapter 4 — Talking to the Outside World

| Listing | Title | File | Type |
|---|---|---|---|
| 4.1 | Aligning Receipt Columns with Field Widths | [`chapter-04/snippets/listing_4_1.c`](chapter-04/snippets/listing_4_1.c) | Snippet |
| 4.2 | First Interactive C Program Using canteen_io.h | [`chapter-04/listing_4_2.c`](chapter-04/listing_4_2.c) | Program |
| 4.3 | Spot All Three Defects | [`chapter-04/labs/listing_4_3.c`](chapter-04/labs/listing_4_3.c) | Debugging lab |
| 4.4 | canteen_v4.c | [`chapter-04/canteen_v4.c`](chapter-04/canteen_v4.c) | Program |

### Chapter 5 — Teaching a Machine to Decide

| Listing | Title | File | Type |
|---|---|---|---|
| 5.1 | Choosing Between Two Mutually Exclusive Paths with if-else (Use %% to Print %) | [`chapter-05/listing_5_1.c`](chapter-05/listing_5_1.c) | Program |
| 5.2 | Multi-Tier else if Ladder with a Nested Student ID Check | [`chapter-05/snippets/listing_5_2.c`](chapter-05/snippets/listing_5_2.c) | Snippet |
| 5.3 | Expressing Compound Eligibility with &&, \|\|, and ! | [`chapter-05/snippets/listing_5_3.c`](chapter-05/snippets/listing_5_3.c) | Snippet |
| 5.4 | Spot and Repair All Three Classic C Conditional Defects | [`chapter-05/labs/listing_5_4.c`](chapter-05/labs/listing_5_4.c) | Debugging lab |
| 5.5 | canteen_v5.c | [`chapter-05/canteen_v5.c`](chapter-05/canteen_v5.c) | Program |

### Chapter 6 — The Art of Doing Things Again

| Listing | Title | File | Type |
|---|---|---|---|
| 6.1 | Why Copy-Pasting Cannot Scale to Real-World Orders | [`chapter-06/listing_6_1.c`](chapter-06/listing_6_1.c) | Program |
| 6.2 | Repeating One Block Dynamically with a while Loop | [`chapter-06/listing_6_2.c`](chapter-06/listing_6_2.c) | Program |
| 6.3 | Choosing for for Known Counts and while for Live Sentinel Events | [`chapter-06/snippets/listing_6_3.c`](chapter-06/snippets/listing_6_3.c) | Snippet |
| 6.4 | Tracing a Nested for Loop | [`chapter-06/listing_6_4.c`](chapter-06/listing_6_4.c) | Program |
| 6.5 | Diagnose Three Classic Loop Defects | [`chapter-06/labs/listing_6_5.c`](chapter-06/labs/listing_6_5.c) | Debugging lab |
| 6.6 | canteen_v6.c | [`chapter-06/canteen_v6.c`](chapter-06/canteen_v6.c) | Program |

### Chapter 7 — The Programming Detective

| Listing | Title | File | Type |
|---|---|---|---|
| 7.1 | Suspect A: Refuses to Compile | [`chapter-07/labs/listing_7_1.c`](chapter-07/labs/listing_7_1.c) | Debugging lab |
| 7.2 | Suspect B: Compiles Cleanly, Crashes on Zero Input | [`chapter-07/labs/listing_7_2.c`](chapter-07/labs/listing_7_2.c) | Debugging lab |
| 7.3 | Suspect C: Expected Rs 30.00, Actually Prints Rs 0.00 | [`chapter-07/labs/listing_7_3.c`](chapter-07/labs/listing_7_3.c) | Debugging lab |
| 7.4 | Defective Billing Application (Investigate Before Repairing) | [`chapter-07/labs/canteen_v7_buggy.c`](chapter-07/labs/canteen_v7_buggy.c) | Debugging lab |
| 7.5 | Repaired canteen_v7.c with Guards and Assertions | [`chapter-07/canteen_v7.c`](chapter-07/canteen_v7.c) | Program |

### Chapter 8 — Teaching the Machine New Skills

| Listing | Title | File | Type |
|---|---|---|---|
| 8.1 | Defining and Calling Both Value-Returning (int) and Action (void) Functions | [`chapter-08/listing_8_1.c`](chapter-08/listing_8_1.c) | Program |
| 8.2 | Predict First: Does apply_bonus Change my_bill in main()? | [`chapter-08/listing_8_2.c`](chapter-08/listing_8_2.c) | Program |
| 8.3 | Diagnose Scope, Return Type, and Pass-by-Value Defects | [`chapter-08/labs/listing_8_3.c`](chapter-08/labs/listing_8_3.c) | Debugging lab |
| 8.4 | canteen_v8.c | [`chapter-08/canteen_v8.c`](chapter-08/canteen_v8.c) | Program |

### Chapter 9 — Managing Hundreds of Things

| Listing | Title | File | Type |
|---|---|---|---|
| 9.1 | Why Individual Variables Cannot Scale | [`chapter-09/snippets/listing_9_1.c`](chapter-09/snippets/listing_9_1.c) | Snippet |
| 9.2 | Declaring, Initializing, Reading, and Updating an Array | [`chapter-09/listing_9_2.c`](chapter-09/listing_9_2.c) | Program |
| 9.3 | Core Array Traversal Patterns: Aggregation and Linear Search | [`chapter-09/snippets/listing_9_3.c`](chapter-09/snippets/listing_9_3.c) | Snippet |
| 9.4 | Diagnose Seed, Start-Index, and Out-of-Bounds Bugs | [`chapter-09/labs/listing_9_4.c`](chapter-09/labs/listing_9_4.c) | Debugging lab |
| 9.5 | canteen_v9.c | [`chapter-09/canteen_v9.c`](chapter-09/canteen_v9.c) | Program |

### Chapter 10 — The City of Memory

| Listing | Title | File | Type |
|---|---|---|---|
| 10.1 | Printing Real Addresses Portably Using %p and (void *) | [`chapter-10/listing_10_1.c`](chapter-10/listing_10_1.c) | Program |
| 10.2 | Indirectly Modifying price Through *p | [`chapter-10/listing_10_2.c`](chapter-10/listing_10_2.c) | Program |
| 10.3 | Debugging Laboratory: Repair Initialization, &, and NULL Safety | [`chapter-10/labs/listing_10_3.c`](chapter-10/labs/listing_10_3.c) | Debugging lab |
| 10.4 | canteen_v10.c | [`chapter-10/canteen_v10.c`](chapter-10/canteen_v10.c) | Program |

### Chapter 11 — Reaching Across Function Boundaries

| Listing | Title | File | Type |
|---|---|---|---|
| 11.1 | Swapping Caller Variables via Pointer Parameters | [`chapter-11/listing_11_1.c`](chapter-11/listing_11_1.c) | Program |
| 11.2 | Returning a Status Code While Filling Two Output Parameters | [`chapter-11/listing_11_2.c`](chapter-11/listing_11_2.c) | Program |
| 11.3 | Always Pass Pointer + Explicit Count as a Pair (const int arr[] Means the Exact Same Thing) | [`chapter-11/snippets/listing_11_3.c`](chapter-11/snippets/listing_11_3.c) | Snippet |
| 11.4 | Debugging Laboratory: Repair Decay, const, and Missing & Bugs | [`chapter-11/labs/listing_11_4.c`](chapter-11/labs/listing_11_4.c) | Debugging lab |
| 11.5 | canteen_v11.c | [`chapter-11/canteen_v11.c`](chapter-11/canteen_v11.c) | Program |

### Chapter 12 — Text, Characters, and Strings

| Listing | Title | File | Type |
|---|---|---|---|
| 12.1 | Inspecting strlen, sizeof, and ASCII Codes (%zu Prints size_t) | [`chapter-12/listing_12_1.c`](chapter-12/listing_12_1.c) | Program |
| 12.2 | Safe Bounded Line Input Using fgets() and strcspn() | [`chapter-12/listing_12_2.c`](chapter-12/listing_12_2.c) | Program |
| 12.3 | Complete Implementation of read_int() Inside canteen_io.h | [`chapter-12/canteen_io.h`](chapter-12/canteen_io.h) | Header |
| 12.4 | Debugging Laboratory: Repair Buffer Size, Newline Stripping, and strcmp | [`chapter-12/labs/listing_12_4.c`](chapter-12/labs/listing_12_4.c) | Debugging lab |
| 12.5 | canteen_v12.c | [`chapter-12/canteen_v12.c`](chapter-12/canteen_v12.c) | Program |

### Chapter 13 — Designing Your Own Data Types

| Listing | Title | File | Type |
|---|---|---|---|
| 13.1 | Three Disconnected Parallel Arrays Ready to Drift Out of Sync | [`chapter-13/snippets/listing_13_1.c`](chapter-13/snippets/listing_13_1.c) | Snippet |
| 13.2 | Defining and Initializing a struct with C17 Designated Initializers | [`chapter-13/listing_13_2.c`](chapter-13/listing_13_2.c) | Program |
| 13.3 | The Two Golden Signatures for Struct Functions | [`chapter-13/snippets/listing_13_3.c`](chapter-13/snippets/listing_13_3.c) | Snippet |
| 13.4 | Defining Clean Custom Types with typedef struct | [`chapter-13/snippets/listing_13_4.c`](chapter-13/snippets/listing_13_4.c) | Snippet |
| 13.5 | Debugging Laboratory: Repair Syntax, Pointer Parameter, and Arrow Usage | [`chapter-13/labs/listing_13_5.c`](chapter-13/labs/listing_13_5.c) | Debugging lab |
| 13.6 | canteen_v13.c | [`chapter-13/canteen_v13.c`](chapter-13/canteen_v13.c) | Program |

### Chapter 14 — Memory on Demand

| Listing | Title | File | Type |
|---|---|---|---|
| 14.1 | Allocating, Checking for NULL, Using, and Freeing Heap Memory | [`chapter-14/listing_14_1.c`](chapter-14/listing_14_1.c) | Program |
| 14.2 | The Temporary Pointer Rule Prevents Memory Leaks on Resize Failure | [`chapter-14/snippets/listing_14_2.c`](chapter-14/snippets/listing_14_2.c) | Snippet |
| 14.3 | Debugging Laboratory: Repair sizeof, NULL Check, realloc, and Use-After-Free | [`chapter-14/labs/listing_14_3.c`](chapter-14/labs/listing_14_3.c) | Debugging lab |
| 14.4 | canteen_v14.c | [`chapter-14/canteen_v14.c`](chapter-14/canteen_v14.c) | Program |

### Chapter 15 — Remembering Across Restarts

| Listing | Title | File | Type |
|---|---|---|---|
| 15.1 | Appending Safely to a Log File Following the 4-Step Lifecycle | [`chapter-15/listing_15_1.c`](chapter-15/listing_15_1.c) | Program |
| 15.2 | Defensive Line-by-Line CSV Parsing with Bounded Scanset | [`chapter-15/snippets/listing_15_2.c`](chapter-15/snippets/listing_15_2.c) | Snippet |
| 15.3 | Debugging Laboratory: Repair NULL Check, !feof Loop, Parse Check, and fclose | [`chapter-15/labs/listing_15_3.c`](chapter-15/labs/listing_15_3.c) | Debugging lab |
| 15.4 | canteen_v15.c | [`chapter-15/canteen_v15.c`](chapter-15/canteen_v15.c) | Program |

### Chapter 16 — Organizing Real C Projects

| Listing | Title | File | Type |
|---|---|---|---|
| 16.1 | Every .h File Must Be Wrapped in #ifndef / #define / #endif | [`chapter-16/canteen_v16/menu.h`](chapter-16/canteen_v16/menu.h) | Project file |
| 16.2 | Internal Linkage Keeps Private Helpers Encapsulated Inside menu.c | [`chapter-16/snippets/listing_16_2.c`](chapter-16/snippets/listing_16_2.c) | Snippet |
| 16.3 | Complete C17 Makefile (Remember: Recipe Lines Must Start with a Real Tab) | [`chapter-16/canteen_v16/Makefile`](chapter-16/canteen_v16/Makefile) | Project file |
| 16.4 | Debugging Laboratory: Repair Include Guard, Header Definition, and Missing Link File | [`chapter-16/labs/listing_16_4_menu.h`](chapter-16/labs/listing_16_4_menu.h) | Debugging lab |
| 16.5 | menu.c (Paired with menu.h from Listing 16.1) | [`chapter-16/canteen_v16/menu.c`](chapter-16/canteen_v16/menu.c) | Project file |
| 16.6 | storage.h | [`chapter-16/canteen_v16/storage.h`](chapter-16/canteen_v16/storage.h) | Project file |
| 16.7 | storage.c | [`chapter-16/canteen_v16/storage.c`](chapter-16/canteen_v16/storage.c) | Project file |
| 16.8 | main.c | [`chapter-16/canteen_v16/main.c`](chapter-16/canteen_v16/main.c) | Project file |

### Chapter 17 — Debugging, Testing, and Finding Hidden Bugs

| Listing | Title | File | Type |
|---|---|---|---|
| 17.1 | Enabling Both AddressSanitizer and UBSan in a Single Compile Command | [`chapter-17/snippets/listing_17_1.sh`](chapter-17/snippets/listing_17_1.sh) | Snippet |
| 17.2 | Sample Live gdb Session Inspecting DynamicMenu and the Call Stack | [`chapter-17/snippets/listing_17_2.txt`](chapter-17/snippets/listing_17_2.txt) | Snippet |
| 17.3 | Debugging Laboratory: Repair Negative-Bill Logic, assert() Side Effect, and Heap Overflow | [`chapter-17/labs/listing_17_3.c`](chapter-17/labs/listing_17_3.c) | Debugging lab |
| 17.4 | test_menu.c | [`chapter-17/canteen_v17/test_menu.c`](chapter-17/canteen_v17/test_menu.c) | Project file |
| 17.5 | Upgraded Makefile with Sanitizer-Protected make test Target | [`chapter-17/canteen_v17/Makefile`](chapter-17/canteen_v17/Makefile) | Project file |

### Chapter 18 — The Complete Canteen System & Where to Go Next

| Listing | Title | File | Type |
|---|---|---|---|
| 18.1 | Safe Command-Line Argument Handling with Graceful Defaults | [`chapter-18/snippets/listing_18_1.c`](chapter-18/snippets/listing_18_1.c) | Snippet |
| 18.2 | billing.h | [`chapter-18/canteen_pro_v18/billing.h`](chapter-18/canteen_pro_v18/billing.h) | Project file |
| 18.3 | billing.c | [`chapter-18/canteen_pro_v18/billing.c`](chapter-18/canteen_pro_v18/billing.c) | Project file |
| 18.4 | main.c (Complete Canteen Pro v18.0 CLI Driver) | [`chapter-18/canteen_pro_v18/main.c`](chapter-18/canteen_pro_v18/main.c) | Project file |
| 18.5 | Production Dual-Mode Makefile (all, test, release, clean) | [`chapter-18/canteen_pro_v18/Makefile`](chapter-18/canteen_pro_v18/Makefile) | Project file |
| — | Complete automated test suite (used by make test) | [`chapter-18/canteen_pro_v18/test_suite.c`](chapter-18/canteen_pro_v18/test_suite.c) | Project file (repository only) |

## Licence

The code in this repository is released under the [MIT License](LICENSE): you may use, copy, modify and
share it freely, including in your own projects, as long as the copyright notice is kept.
The book's text and illustrations are not covered by this licence; they remain
© 2026 Divyesh Dixit, all rights reserved.
