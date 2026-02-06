# get_next_line

<p align="left">
  <img src="https://img.shields.io/badge/42-000000?style=for-the-badge&logo=42&logoColor=white" alt="42 Badge"/>
  <img src="https://img.shields.io/badge/1337-000000?style=for-the-badge&logoColor=white" alt="1337 Badge"/>
  <img src="https://img.shields.io/badge/UM6P-FF8C00?style=for-the-badge" alt="UM6P Badge"/>
  <img src="https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white" alt="C Badge"/>
  <img src="https://img.shields.io/badge/Ubuntu-E95420?style=for-the-badge&logo=ubuntu&logoColor=white" alt="Ubuntu Badge"/>
  <img src="https://img.shields.io/badge/VIM-%2311AB00?style=for-the-badge&logo=vim&logoColor=white" alt="Vim Badge"/>
</p>

---

A from-scratch implementation of a function that reads a line from a file descriptor in C. No shortcuts — just static variables, buffer management, and careful memory handling.

## 📖 What is this?

A custom function that reads and returns one line at a time from a file descriptor. This is a fundamental project at 42/1337 that teaches you about **static variables**, **file descriptors**, and **dynamic memory management**.

**The goal:** Read content from a file descriptor, return it line by line (including the `\n`), and handle multiple consecutive calls seamlessly — all while managing memory properly.

**Allowed functions:** `read`, `malloc`, `free`

## 🎯 Function Prototype

```c
char *get_next_line(int fd);
```

| Parameter | Description |
|-----------|-------------|
| `fd` | The file descriptor to read from |
| **Return** | The line read (including `\n`), or `NULL` if EOF or error |

## ⚙️ How It Works

```
┌─────────────────────────────────────────────────────────────────┐
│                         get_next_line                           │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│   1. Check if buffer has leftover data from previous call       │
│                           ↓                                     │
│   2. Read BUFFER_SIZE bytes from fd into buffer                 │
│                           ↓                                     │
│   3. Accumulate data until '\n' is found (or EOF)               │
│                           ↓                                     │
│   4. Extract the line (up to and including '\n')                │
│                           ↓                                     │
│   5. Keep remaining data in static buffer for next call         │
│                           ↓                                     │
│   6. Return the extracted line                                  │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘
```

## 📁 Project Structure

```
get_next_line/
├── main/
│   ├── get_next_line.c           # Core function & reading logic
│   ├── get_next_line_utils.c     # Helper functions
│   └── get_next_line.h           # Header file
├── bonus/
│   ├── get_next_line_bonus.c     # Multi-fd support version
│   ├── get_next_line_utils_bonus.c
│   └── get_next_line_bonus.h
└── README.md
```

## 🔧 The Functions

### Core Function

```c
char    *get_next_line(int fd);
```
Returns the next line from the file descriptor, or `NULL` on EOF/error.

### Helper Functions

| Function | Description |
|----------|-------------|
| `ft_strlen` | Returns the length of a string |
| `ft_strdup` | Duplicates a string with malloc |
| `ft_strchr` | Checks if a character exists in a string |
| `ft_memcpy` | Copies n bytes from src to dest |
| `ft_strjoin` | Joins two strings into a new allocated string |
| `fix_buffer` | Shifts buffer content after extracting a line |
| `cut_line` | Extracts a line from the accumulated string |

## 🚀 Bonus Features

The bonus version supports **multiple file descriptors simultaneously**:

```c
// Read from multiple files at once
char *line1 = get_next_line(fd1);  // Line from file 1
char *line2 = get_next_line(fd2);  // Line from file 2
char *line3 = get_next_line(fd1);  // Next line from file 1
```

This is achieved using a **static array of buffers** indexed by file descriptor:
```c
static char *buffer[1024];  // One buffer per possible fd
```

## 🛠️ Compilation

```bash
# Clone the repository
git clone https://github.com/YourUsername/get_next_line.git
cd get_next_line

# Compile with your main file (mandatory version)
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main/get_next_line.c main/get_next_line_utils.c your_main.c

# Compile bonus version
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 bonus/get_next_line_bonus.c bonus/get_next_line_utils_bonus.c your_main.c
```

### Buffer Size

The `BUFFER_SIZE` can be defined at compile time:
```bash
-D BUFFER_SIZE=1     # Read 1 byte at a time (slow but works)
-D BUFFER_SIZE=42    # Read 42 bytes at a time
-D BUFFER_SIZE=9999  # Read 9999 bytes at a time (faster for large files)
```

## 📝 Usage Example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;
    int     line_count;

    fd = open("example.txt", O_RDONLY);
    if (fd == -1)
        return (1);
    
    line_count = 1;
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("Line %d: %s", line_count++, line);
        free(line);  // Don't forget to free!
    }
    
    close(fd);
    return (0);
}
```

### Reading from Standard Input

```c
char *line;

while ((line = get_next_line(0)) != NULL)  // fd 0 = stdin
{
    printf("You typed: %s", line);
    free(line);
}
```

## 🧠 What I Actually Learned

### Static Variables Are Powerful
The key insight of this project: **static variables persist between function calls**. This allows the buffer to retain leftover data after returning a line, ready for the next call.

```c
static char *buffer;  // Lives across all get_next_line calls
```

### Buffer Management is Tricky
When you read `BUFFER_SIZE` bytes, you might get:
- Part of a line
- Exactly one line
- Multiple lines

You need to handle all cases and preserve any extra data for future calls.

### Memory Leaks Are Easy to Create
Every `malloc` needs a corresponding `free`. Tracking allocations through string joins, line extractions, and error cases requires careful attention.

### Edge Cases Are Everything
- Empty file
- File with no newline at the end
- Single character file
- Very long lines (longer than BUFFER_SIZE)
- Invalid file descriptor
- BUFFER_SIZE of 1
- BUFFER_SIZE of 10000000

### The Static Array Pattern (Bonus)
Using `static char *buffer[1024]` allows tracking state for up to 1024 different file descriptors simultaneously — one buffer per fd.

## ⚠️ Edge Cases Handled

| Case | Behavior |
|------|----------|
| `fd < 0` | Returns `NULL` |
| `fd >= 1024` | Returns `NULL` |
| `BUFFER_SIZE <= 0` | Returns `NULL` |
| Empty file | Returns `NULL` |
| No newline at EOF | Returns the remaining content |
| Read error | Returns `NULL`, frees buffer |

## 🧪 Testing

Test with different buffer sizes to ensure robustness:

```bash
# Test with small buffer
cc -D BUFFER_SIZE=1 main/*.c test_main.c && ./a.out

# Test with medium buffer
cc -D BUFFER_SIZE=42 main/*.c test_main.c && ./a.out

# Test with large buffer
cc -D BUFFER_SIZE=10000 main/*.c test_main.c && ./a.out
```

## 📋 Notes

- ✅ Compiled with `-Wall -Wextra -Werror`
- ✅ No memory leaks (tested with Valgrind)
- ✅ Follows the 42 Norm
- ✅ Handles multiple file descriptors (bonus)
- ✅ Works with any `BUFFER_SIZE` > 0
