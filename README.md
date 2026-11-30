# Get Next Line

*\*This project has been created as part of the 42 curriculum by zahmamed\**

## Description

**Get Next Line (GNL)** is a C programming project whose goal is to implement a function capable of reading a file descriptor one line at a time.

The function `get_next_line()` returns one line per call, including the newline character (`\n`) when it is present. It preserves any remaining data between successive calls, allowing the program to continue reading from where it stopped.

The main challenge is to manage dynamic memory, file reading, static variables, and string manipulation while respecting the constraints of the 42 project.

## Understanding File Descriptors and File Reading

Before understanding how `get_next_line()` works, it is important to understand how a process accesses a file through the operating system.

In Unix-like systems, a program does not directly manipulate a file stored on the disk. Instead, it uses a **file descriptor**, an integer managed by the operating system.

The process involves three important mechanisms: `open()`, the file descriptor table, and `read()`.

### 1. Opening a file with `open()`

The `open()` system call requests the operating system to open a file.

For example:

```c
int fd;

fd = open("example.txt", O_RDONLY);
```

Here:

- `"example.txt"` is the path of the file.
- `O_RDONLY` specifies that the file is opened in read-only mode.
- `fd` receives the file descriptor returned by the operating system.

The return value of `open()` is:

| Return value | Meaning                                                                 |
| ------------ | ----------------------------------------------------------------------- |
| `fd >= 0`    | Success: a valid file descriptor is returned.                           |
| `-1`         | Failure: the file could not be opened, and `errno` indicates the error. |

When successful, `open()` normally returns the lowest available file descriptor for the process.

The first three descriptors are conventionally reserved for standard streams:

| File descriptor | Standard stream                 |
| --------------- | ------------------------------- |
| `0`             | Standard input (`stdin`)        |
| `1`             | Standard output (`stdout`)      |
| `2`             | Standard error (`stderr`)       |
| `3` and above   | Other opened files or resources |

**Important:** A file descriptor is not a pointer to the file on the disk. It is an integer used by the process to refer to an opened resource.

### 2. The File Descriptor Table

When a process opens a file, the operating system maintains an internal mapping called the **file descriptor table**.

Each process has its own file descriptor table. The descriptor returned by `open()` is used as an index in this table.

Conceptually, the relationship looks like this:

```text
              PROCESS
                 |
                 v
       FILE DESCRIPTOR TABLE
       +-------------------+
       | FD 0              | ---> Standard input
       +-------------------+
       | FD 1              | ---> Standard output
       +-------------------+
       | FD 2              | ---> Standard error
       +-------------------+
       | FD 3              | ---> Open file description
       +-------------------+             |
                                          v
                                KERNEL OPEN FILE TABLE
                                +----------------------+
                                | File status flags    |
                                | Current file offset  |
                                | Reference to file    |
                                +----------------------+
                                          |
                                          v
                                    FILE SYSTEM
                                +----------------------+
                                | File metadata       |
                                | File content        |
                                +----------------------+
```

This is a simplified conceptual representation of the relationship between a process and an opened file.

The important distinction is:

- The **file descriptor table** maps an integer to an entry managed by the kernel.
- The **open file description** maintains information about the opened file, including its current reading position (file offset).
- The underlying file is represented by filesystem structures and its content is stored on the storage device.

For example, if `open()` returns `3`, the process uses the integer `3` to identify the corresponding entry in its file descriptor table.

When `read(3, ...)` is called, the operating system uses this mapping to identify which opened file should be read.

The file descriptor is therefore an identifier used to access an opened resource, not the physical address of the file.

### 3. Reading data with `read()`

Once a file has been opened, the program can use the `read()` system call to retrieve its content.

Its prototype is:

```c
ssize_t read(int fd, void *buf, size_t count);
```

Each argument has a specific role:

| Argument | Meaning                                            |
| -------- | -------------------------------------------------- |
| `fd`     | File descriptor identifying the opened resource.   |
| `buf`    | Memory address where the data read will be stored. |
| `count`  | Maximum number of bytes requested.                 |

For example:

```c
char buffer[10];
ssize_t bytes_read;

bytes_read = read(fd, buffer, 10);
```

This requests up to 10 bytes from the opened file and stores the bytes obtained in `buffer`.

Notice that `read()` does not understand lines, words, or characters as logical units. It simply reads bytes.

#### Return values of `read()`

The return type is `ssize_t`, a signed integer type that allows the function to return either a non-negative number or `-1`.

There are three possible outcomes:

| Return value | Meaning                        | Interpretation                                      |
| ------------ | ------------------------------ | --------------------------------------------------- |
| `> 0`        | Number of bytes actually read. | Data was successfully retrieved.                    |
| `0`          | End of file (EOF).             | No more bytes are available to read.                |
| `-1`         | Reading error.                 | The operation failed; `errno` indicates the reason. |

**Case 1: Positive value**

If `read()` returns `5`, it means that 5 bytes were successfully copied into the buffer.

Even if the requested count was 10, the function may return fewer bytes. A successful read does not guarantee that the requested number of bytes has been obtained.

**Case 2: Zero**

If `read()` returns `0`, the end of the file has been reached. There is no more data available from the current file position.

**Case 3: Negative value**

If `read()` returns `-1`, an error occurred during the reading operation. The program must handle this situation appropriately.

#### File Offset

Another important concept is the **file offset**.

An open file description maintains a position indicating where the next read operation will begin.

For example, suppose a file contains:

```text
ABCDEFGHIJ
```

If the program reads 4 bytes, the result is:

```text
First read:  ABCD
```

The file offset advances by 4 bytes.

The next call to `read()` starts from the updated position:

```text
Second read: EFGH
```

Then:

```text
Third read:  IJ
```

The file offset advances by the number of bytes actually read, not necessarily by the requested count.

This behavior allows successive calls to `read()` to continue reading from the previous position without starting again from the beginning of the file.

### Connection with Get Next Line

These operating system mechanisms are the foundation of the Get Next Line project.

The `get_next_line()` function uses the file descriptor provided by the caller to retrieve bytes through `read()`.

However, `read()` has no knowledge of line boundaries. It may read:

- Only part of a line.
- Exactly one line.
- Several complete lines.
- The end of one line and the beginning of another.

This is why GNL needs an additional mechanism to manage the data returned by `read()`.

The implementation uses a **static stash** to accumulate the bytes read and preserve any characters that have not yet been returned to the caller.

## Project Structure

The project is organized into three main files:

| File                    | Description                                                                                |
| ----------------------- | ------------------------------------------------------------------------------------------ |
| `get_next_line.c`       | Main implementation of `get_next_line()` and its internal reading and extraction logic.    |
| `get_next_line_utils.c` | Utility functions for string length, concatenation, line extraction, and stash management. |
| `get_next_line.h`       | Header file containing required includes, macros, and function prototypes.                 |

## How It Works

The implementation relies on a static variable called `stash`, which stores characters read from the file descriptor but not yet returned to the caller.

The reading process can be divided into several steps:

### 1. Reading data

The `read()` system call reads up to `BUFFER_SIZE` bytes from the file descriptor into a temporary buffer.

### 2. Accumulating data

The newly read characters are appended to the `stash`.

Reading continues until:

- A newline character (`\n`) is found.
- The end of the file (EOF) is reached.
- A reading or memory allocation error occurs.

### 3. Extracting a line

Once a complete line is available, the function extracts the first line from the `stash`.

The returned string includes the newline character when one exists.

### 4. Preserving the remaining data

After extracting a line, the remaining characters are kept in the `stash`.

This is important because one call to `read()` can retrieve several lines at once. The function must return only one line per call without losing the remaining data.

### 5. Repeating the process

On the next call, `get_next_line()` continues using the preserved data before reading more bytes from the file descriptor.

This process continues until there is no more data to return.

## Static Variable

The implementation uses a static variable to preserve the `stash` between successive calls to `get_next_line()`.

Unlike an ordinary local variable, a static local variable retains its value throughout the execution of the program.

This allows the function to maintain its reading state between calls without requiring the caller to manage the intermediate data.

## Compilation

The `BUFFER_SIZE` macro determines how many bytes are requested by each call to `read()`.

To compile the project sources with a custom buffer size:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c get_next_line.h main.c -o gnl
```

You can change `42` to another positive value to experiment with different buffer sizes.

To use the default buffer size defined in the header:

```bash
cc -Wall -Wextra -Werror -c get_next_line.c get_next_line_utils.c get_next_line.h main.c
```

These commands compile the source files into object files. To build a standalone test executable, add your own `main.c` test file and link all the sources together.

## Usage

The function prototype is:

```c
char *get_next_line(int fd);
```

- `fd`: The file descriptor to read from.
- **Return value:** A dynamically allocated string containing the next line, or `NULL` when there is no more data or when an error occurs.

The caller is responsible for freeing the returned string.

Example of usage:

```c
int fd;
char *line;

fd = open("example.txt", O_RDONLY);
if (fd < 0)
    return (1);

while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}

close(fd);
```

## Testing

The implementation was tested with different buffer sizes and a variety of input files.

### Buffer sizes tested

- `BUFFER_SIZE=1`
- `BUFFER_SIZE=5`
- `BUFFER_SIZE=42`
- `BUFFER_SIZE=1000`

### Test cases

- Empty files.
- Files containing a single line.
- Files without a final newline.
- Files containing only newline characters.
- Multiple consecutive empty lines.
- Files containing several lines.
- Lines shorter than, equal to, and longer than the buffer size.
- Long lines containing 10,000 characters.
- Mixed sequences of short and long lines.

### Memory testing

Valgrind was used to check memory management and detect memory leaks.

The tested cases reported:

- No definitely lost memory.
- No indirectly lost memory.
- No memory errors.
- No allocated memory remaining at program exit.

### Test results

| Verification           | Result       |
| ---------------------- | ------------ |
| Functional comparisons | 52/52 passed |
| Buffer configurations  | 4            |
| Test files             | 13           |
| Valgrind executions    | 13           |
| Valgrind errors        | 0            |
| Memory leaks detected  | 0            |

## Learning Objectives

This project provides practical experience with several important C programming concepts:

- File descriptors and file reading.
- The `open()`, `read()`, and `close()` system calls.
- File descriptor tables and open file descriptions.
- Static variables and variable lifetime.
- Dynamic memory allocation.
- String manipulation and concatenation.
- Buffer management.
- End-of-file handling.
- Memory ownership and memory leak prevention.
- Modular programming and function decomposition.

## Resources

\


\- [42 School]\([https://42.fr/](https://42.fr/))

\- [Linux \`read()\` Manual]\([https://pubs.opengroup.org/onlinepubs/009604599/functions/read.html](https://pubs.opengroup.org/onlinepubs/009604599/functions/read.html))

\- [Linux \`open()\` Manual]\([https://pubs.opengroup.org/onlinepubs/009604599/functions/open.html](https://pubs.opengroup.org/onlinepubs/009604599/functions/open.html))

\- [Linux \`close()\` Manual]\([https://pubs.opengroup.org/onlinepubs/009604599/functions/close.html](https://pubs.opengroup.org/onlinepubs/009604599/functions/close.html))

\- [Linux \`malloc()\` Manual]\([https://man7.org/linux/man-pages/man3/malloc.3.html](https://man7.org/linux/man-pages/man3/malloc.3.html))

\- [Valgrind Documentation]\([https://valgrind.org/docs/manual/manual.html](https://valgrind.org/docs/manual/manual.html))

## Author

**Zakaria Hmamed**

- GitHub: [zakariahmamed](https://github.com/zakariahmamed)

