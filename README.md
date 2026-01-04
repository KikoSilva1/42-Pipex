Pipex

Pipex is a simple program that mimics the behavior of the shell pipe (|). It allows you to execute two commands in sequence where the output of the first command is sent as input to the second command, reading from an input file and writing to an output file.

Features

Reads input from a file (infile.txt)

Executes a first command and pipes its output to a second command

Writes the final output to an output file (outfile.txt)

Handles errors gracefully (invalid commands, missing files, etc.)

Usage
./pipex infile.txt "<1st_command>" "<2nd_command>" outfile.txt


Example:

./pipex infile.txt "grep hello" "wc -l" outfile.txt


This is equivalent to the shell command:

< infile.txt grep hello | wc -l > outfile.txt

Requirements

Must be compiled using the provided Makefile

Works on Unix-like systems

Written in C

Compilation

Simply run:

make


This will generate the executable:

./pipex

Error Handling

If the program is run incorrectly:

./pipex


It will print:

Error, usage: ./pipex infile.txt <1st cmd> <2nd cmd> outfile.txt


The program checks for:

Missing input/output files

Invalid commands

System call errors

Notes

This project is designed to practice low-level process handling and piping in C.

After execution, outfile.txt will contain the final result of the piped commands.
