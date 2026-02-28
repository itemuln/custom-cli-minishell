#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

/* ===========================
   Command: dir
   =========================== */
void cmd_dir() {
    DIR *d = opendir(".");
    struct dirent *dir;

    if (!d) {
        perror("opendir");
        return;
    }

    while ((dir = readdir(d)) != NULL) {
        printf("%s\n", dir->d_name);
    }

    closedir(d);
}

/* ===========================
   Command: create <file>
   =========================== */
void cmd_create(char *filename) {
    if (!filename) {
        printf("Usage: create <filename>\n");
        return;
    }

    int fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        return;
    }

    close(fd);
}

/* ===========================
   Command: input <file> <data>
   =========================== */
void cmd_input(char *filename, char *data) {
    if (!filename || !data) {
        printf("Usage: input <filename> <data>\n");
        return;
    }

    int fd = open(filename, O_WRONLY | O_APPEND);
    if (fd < 0) {
        perror("open");
        return;
    }

    write(fd, data, strlen(data));
    write(fd, "\n", 1);

    close(fd);
}

/* ===========================
   Command: rename <old> <new>
   =========================== */
void cmd_rename(char *oldname, char *newname) {
    if (!oldname || !newname) {
        printf("Usage: rename <oldname> <newname>\n");
        return;
    }

    if (rename(oldname, newname) != 0) {
        perror("rename");
    }
}

/* ===========================
   Command: del <file>
   =========================== */
void cmd_del(char *filename) {
    if (!filename) {
        printf("Usage: del <filename>\n");
        return;
    }

    if (unlink(filename) != 0) {
        perror("unlink");
    }
}

/* ===========================
   Command: cd <directory>
   =========================== */
void cmd_cd(char *path) {
    if (!path) {
        printf("Usage: cd <directory>\n");
        return;
    }

    if (chdir(path) != 0) {
        perror("chdir");
    }
}

/* ===========================
   Command: help
   =========================== */
void cmd_help(char *command) {

    if (!command) {
        printf("Available commands:\n");
        printf("  dir                 - List directory contents\n");
        printf("  create <file>       - Create a new file\n");
        printf("  input <file> <data> - Append data to file\n");
        printf("  rename <old> <new>  - Rename file\n");
        printf("  del <file>          - Delete file\n");
        printf("  cd <dir>            - Change directory\n");
        printf("  help [command]      - Show help\n");
        printf("  exit                - Exit shell\n");
        return;
    }

    if (strcmp(command, "dir") == 0)
        printf("dir: Lists files in current directory\n");

    else if (strcmp(command, "create") == 0)
        printf("create <file>: Creates or overwrites a file\n");

    else if (strcmp(command, "input") == 0)
        printf("input <file> <data>: Appends text to file\n");

    else if (strcmp(command, "rename") == 0)
        printf("rename <old> <new>: Renames a file\n");

    else if (strcmp(command, "del") == 0)
        printf("del <file>: Deletes a file\n");

    else if (strcmp(command, "cd") == 0)
        printf("cd <dir>: Changes current working directory\n");

    else
        printf("No help available for '%s'\n", command);
}

/* ===========================
   MAIN LOOP
   =========================== */
int main() {

    char input[256];

    while (1) {

        printf(">> ");

        if (!fgets(input, sizeof(input), stdin))
            break;

        char *cmd = strtok(input, " \n");

        if (!cmd)
            continue;

        if (strcmp(cmd, "dir") == 0) {
            cmd_dir();
        }
        else if (strcmp(cmd, "create") == 0) {
            char *arg1 = strtok(NULL, " \n");
            cmd_create(arg1);
        }
        else if (strcmp(cmd, "input") == 0) {
            char *arg1 = strtok(NULL, " \n");
            char *arg2 = strtok(NULL, "\n");
            cmd_input(arg1, arg2);
        }
        else if (strcmp(cmd, "rename") == 0) {
            char *arg1 = strtok(NULL, " \n");
            char *arg2 = strtok(NULL, " \n");
            cmd_rename(arg1, arg2);
        }
        else if (strcmp(cmd, "del") == 0) {
            char *arg1 = strtok(NULL, " \n");
            cmd_del(arg1);
        }
        else if (strcmp(cmd, "cd") == 0) {
            char *arg1 = strtok(NULL, " \n");
            cmd_cd(arg1);
        }
        else if (strcmp(cmd, "help") == 0) {
            char *arg1 = strtok(NULL, " \n");
            cmd_help(arg1);
        }
        else if (strcmp(cmd, "exit") == 0) {
            break;
        }
        else {
            printf("Unknown command. Type 'help' for available commands.\n");
        }
    }

    return 0;
}
