# mysh

A tiny Linux shell written in C.

## What it does
- Shows a prompt and reads a command
- Splits the line into words (`ls -l /home` becomes `ls`, `-l`, `/home`)
- Runs the command in a child process with `fork`, `execvp` and `wait`
- Has two built-in commands: `cd` and `exit`

## Build
gcc -Wall -o mysh mysh.c

## Run
./mysh

## Example
mysh> ls -l
mysh> cd /tmp
mysh> pwd
/tmp
mysh> exit

## What I learned
How Linux starts programs: `fork` makes a copy of the shell,
`execvp` turns the copy into the command, and `wait` lets the
shell wait until it finishes. `cd` has to be built in, because
a child process can't change its parent's folder.

## Next
Pipes, so `cat file | grep word` works inside mysh.