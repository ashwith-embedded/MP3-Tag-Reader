# MP3 Tag Reader and Editor

This project is developed using C to view and modify metadata information stored in MP3 files.


## Overview

The MP3 Tag Reader and Editor allows users to view and modify ID3v2 metadata stored in MP3 files.

It supports operations such as displaying existing tag information and updating individual fields like song title, artist, album, year, genre, and comment.

The application uses command-line arguments to perform different operations based on user input.

## Features

- **View MP3 Tags:** Displays metadata information from an MP3 file.
- **Edit MP3 Tags:** Allows users to update individual metadata fields.
- **Multiple Tag Support:** Supports editing title, artist, album, year, genre, and comment.
- **Command-Line Arguments:** Performs operations using different command-line options.
- **Help Option:** Displays usage instructions.
- **File Handling:** Reads and updates MP3 metadata using binary file operations.

## Technologies Used

- **Programming Language:** C
- **Concepts Used:**
  - File Handling
  - Binary File Operations
  - Structures
  - Pointers
  - Dynamic Memory Allocation
  - String Handling
  - Command-Line Arguments
  - Endian Conversion

## Supported Operations

| Option | Description |
|---|---|
| `--help` | Displays help information |
| `-V` | Displays MP3 file tags |
| `-e` | Edits MP3 file metadata |
| `-t` | Updates song title |
| `-a` | Updates artist name |
| `-A` | Updates album name |
| `-y` | Updates year |
| `-g` | Updates genre |
| `-c` | Updates comment |

## Compilation

Compile the source files using GCC:

```bash
gcc *.c -o mp3_tag_reader
```

## Execution

**1. Display help information**

```bash
./mp3_tag_reader --help
```

**2. View MP3 file tags**

```bash
./mp3_tag_reader -V sample.mp3
```

**3. Edit song title**

```bash
./mp3_tag_reader -e sample.mp3 -t "New Title"
```

**4. Edit artist name**

```bash
./mp3_tag_reader -e sample.mp3 -a "New Artist"
```

**5. Edit album name**

```bash
./mp3_tag_reader -e sample.mp3 -A "New Album"
```

**6. Edit year**

```bash
./mp3_tag_reader -e sample.mp3 -y "2026"
```

**7. Edit genre**

```bash
./mp3_tag_reader -e sample.mp3 -g "Rock"
```

**8. Edit comment**

```bash
./mp3_tag_reader -e sample.mp3 -c "New Comment"
```

## What I Learned

Through this project, I gained practical experience in:

- Working with binary files using file handling in C.
- Understanding the structure of ID3v2 tags and MP3 metadata.
- Using dynamic memory allocation to handle variable-sized frame data.
- Performing endian conversion while handling frame sizes.
- Using pointers and string operations to modify metadata.
- Working with command-line arguments to make the application easier to use.
