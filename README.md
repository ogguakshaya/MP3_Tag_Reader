🎵 MP3 ID3v1 Tag Reader & Editor (C Project)

A complete implementation of an MP3 ID3v1 Tag Reader and Editor using the C programming language.
This project allows you to view, update, and create ID3v1 tags stored inside MP3 audio files.

📜 Overview

ID3v1 tags store metadata such as Title, Artist, Album, Year, Comment, and Genre at the last 128 bytes of an MP3 file.

This project provides:

A robust reader to display existing metadata

A full-featured editor to modify individual fields

Automatic tag creation if missing

All operations are performed using simple command-line options.

🧠 Features

✔️ Read existing ID3v1 tag
✔️ Edit individual fields
✔️ Create a new tag if not present
✔️ Modular code structure
✔️ User-friendly command-line interface
✔️ Works with any MP3 file
✔️ Pure C implementation (no external libraries)

📂 Project Structure
├── edit.c              # Reads, edits, and writes ID3v1 tags
├── id3.h               # Tag structure + function prototypes
├── utils.c             # Helper functions
├── utils.h
├── Makefile            # Build script
├── README.md           # This file
└── sample/
    ├── song.mp3        # Input file
    └── output.mp3      # After editing

🚀 Usage
📌 Compile
make

🔍 View MP3 Metadata
./a.out -v <mp3_file>


Example:

./a.out -v song.mp3

✏️ Edit Specific Fields

General format:

./a.out -e -<field_flag> <value> <mp3_file>

Examples
Change Title
./a.out -e -t "Honey Song" Song.mp3

Change Artist
./a.out -e -a "Yo Yo Honey Singh" Song.mp3

Change Album
./a.out -e -b "Hi Nanna" Song.mp3

Change Year
./a.out -e -y 2023 Song.mp3

Change Comment
./a.out -e -m "High Bass Mix" Song.mp3

Change Genre
./a.out -e -g 2 Song.mp3


If no tag exists, the program creates one automatically:

No TAG found, creating new ID3v1 tag...
Comment updated successfully.

🧠 Supported ID3v1 Fields
Field	Size	Description
Title	30 bytes	Name of the song
Artist	30 bytes	Singer / Composer
Album	30 bytes	Movie / Album name
Year	4 bytes	Release year
Comment	30 bytes	Notes
Genre	1 byte	Integer from 0–255
🧩 How ID3v1 Tag Works

ID3v1 is a fixed 128-byte structure placed at the end of an MP3 file.

| TAG | Title | Artist | Album | Year | Comment | Genre |


First 3 bytes: "TAG"

Next 30: Title

Next 30: Artist

Next 30: Album

Next 4: Year

Next 30: Comment

Last 1: Genre

Your program reads these fields, updates values, and writes them back safely.

🛠️ Dependencies

Uses only standard C libraries:

stdio.h
string.h
stdlib.h
ctype.h


No external dependencies ✔️
Cross-platform compatible ✔️

🧪 Sample Outputs
Viewing Tag:
Title   : Honey Song
Artist  : Honey Singh
Album   : Hi Nanna
Year    : 2023
Comment : High Bass Mix
Genre   : 2

Editing Tag:
Opening MP3 file...
TAG found.
Updating Title...
Title updated successfully!

Creating New Tag:
Error: MP3 does not contain ID3v1 tag.
Creating new tag...
Tag created and Comment updated successfully!

🧑‍💻 Author

Oggu Akshaya
📧 ogguakshaya37@gmail.com