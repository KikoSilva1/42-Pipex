# Pipex

**Pipex** is a simple program that mimics the behavior of the shell pipe (`|`). It allows you to execute two commands in sequence where the output of the first command is sent as input to the second command, reading from an input file and writing to an output file.

---

## Features

- Reads input from a file (`infile.txt`)
- Executes a first command and pipes its output to a second command
- Writes the final output to an output file (`outfile.txt`)
- Handles errors gracefully (invalid commands, missing files, etc.)

---

## Usage

```bash
./pipex infile.txt "<1st_command>" "<2nd_command>" outfile.txt
```
##Example:
```bash
./pipex infile.txt "grep hello" "wc -l" outfile.txt
```
This is equivalent to the shell command:
```bash
 grep hello < infile.txt | wc -l > outfile.txt
```
To compile run:
```bash
make
```


