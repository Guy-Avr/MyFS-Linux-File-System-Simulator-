# MyFs File System

## Project Purpose and Implementation

This project implements a simple file system called MyFs that supports basic file operations such as creating, reading, writing, and deleting files in a simulated block device environment.

---

## How to Build and Run the Simulator

```bash
mkdir build
cd build
cmake ..
make
./myfs /tmp/some_new_file
```

---

## Basic Usage Example
```bash
myfs$ touch filename    # Create a new file named "filename"
myfs$ edit filename     # Edit the content of the file
myfs$ cat filename      # Display the file content
myfs$ ls                # List all files
myfs$ rm filename       # Remove the file
```

---

## Implemented Files and Their Roles

- **myfs.h / myfs.cpp** – Implementation of the file system: inode management, file creation, reading, writing, and deletion.
- **vfs.cpp** – Virtual File System layer to interact with MyFs.

---

## Data Storage and File Management

- Data is stored using an array of inodes, where each inode represents a file.
- Each inode stores the file name, size, block address, and usage flag.
- Each file is stored in a unique data block on the disk.
- The inode array is loaded from and saved to the disk on every read/write operation.
- File content is read and written directly to the appropriate data blocks.