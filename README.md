# Custom CLI Minishell (Linux)
# Distro: Arch Linux
This project implements a simple Command Line Interface in C.

## Features

- dir  → list directory contents
- create <file> → create file
- input <file> <text> → append text
- rename <old> <new> → rename file
- del <file> → delete file
- cd <path> → change directory
- help → show commands
- exit → quit shell

## Build

gcc -Wall -std=c11 minishell.c -o minishell

## Run

./minishell

## Concepts Covered

- POSIX system calls
- open / write / close
- rename / unlink
- opendir / readdir
- chdir
- Process working directory
- Basic command parsing

## Author

I.Temuulen
