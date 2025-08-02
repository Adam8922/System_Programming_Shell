#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

extern char **environ;

int microshell_main(int argc, char *argv[]) {
    int last_exit_status = 0;
    
    // Main shell loop
    while(1) {
        // Variables for command processing
        char input_string[20000];
        char *token;
        char *args[10000];
        int arg_count = 0;
        char input_copy[20000];
        size_t len;
        char cwd[20000];
        pid_t pid;
        int status;
        
        // Show prompt and get user input
        printf("Enter a string: ");
        fflush(stdout);
        
        if(!fgets(input_string, sizeof(input_string), stdin)) {
            return last_exit_status;
        }

        // Remove newline from input
        len = strlen(input_string);
        if (len > 0 && input_string[len - 1] == '\n') {
            input_string[len - 1] = '\0';
            len--;
        }
        
        // Skip empty input
        if (len == 0) {
            continue;
        }

        // Split input into arguments
        strcpy(input_copy, input_string);
        token = strtok(input_copy, " ");
        while (token != NULL && arg_count < 9999) {
            args[arg_count++] = token;
            token = strtok(NULL, " ");
        }
        args[arg_count] = NULL;
        
        if (arg_count == 0) {
            continue;
        }

        // Handle environment variable assignment
        if (arg_count == 1) {
            char *eq_pos = strchr(args[0], '=');
            if (eq_pos != NULL && eq_pos != args[0]) {
                char *env_assignment = strdup(args[0]);
                if (env_assignment != NULL) {
                    putenv(env_assignment);
                }
                continue;
            }
        }

        // Handle export command
        if (arg_count == 2 && strcmp(args[0], "export") == 0) {
            char *eq_pos = strchr(args[1], '=');
            if (eq_pos != NULL && eq_pos != args[1]) {
                char *env_assignment = strdup(args[1]);
                if (env_assignment != NULL) {
                    putenv(env_assignment);
                }
            }
            continue;
        }

        // Replace $variables with their values
        int env_error = 0;
        for (int i = 0; i < arg_count; i++) {
            char *dollar_pos = strchr(args[i], '$');
            if (dollar_pos != NULL) {
                char arg_copy[10000] = {0};
                int prefix_len = dollar_pos - args[i];
                strncpy(arg_copy, args[i], prefix_len);
                arg_copy[prefix_len] = '\0';
                
                char *var_name = dollar_pos + 1;
                char *var_value = getenv(var_name);
                
                if (var_value != NULL) {
                    strncat(arg_copy, var_value, sizeof(arg_copy) - strlen(arg_copy) - 1);
                    args[i] = strdup(arg_copy);
                } else {
                    args[i] = strdup(arg_copy);
                }
            }
        }
    
        // Process built-in commands
        if (strcmp(args[0], "exit") == 0) {
            printf("Good Bye\n");
            return last_exit_status;
        } else if (strcmp(args[0], "cd") == 0) {
            // Change directory
            if (arg_count > 1) {
                if (chdir(args[1]) != 0) {
                    printf("cd: %s: No such file or directory\n", args[1]);
                    last_exit_status = 1;
                } else {
                    last_exit_status = 0;
                }
            } else {
                char *home = getenv("HOME");
                if (home != NULL) {
                    if (chdir(home) != 0) {
                        perror("cd");
                        last_exit_status = 1;
                    } else {
                        last_exit_status = 0;
                    }
                } else {
                    last_exit_status = 0;
                }
            }
        } else if (strcmp(args[0], "pwd") == 0) {
            // Print current directory
            char *current_dir = getcwd(NULL, 0);
            if (current_dir != NULL) {
                printf("%s\n", current_dir);
                free(current_dir);
                last_exit_status = 0;
            } else {
                perror("pwd");
                last_exit_status = 1;
            }
        } else {
            // Run external command
            pid = fork();
            if (pid == 0) {
                // Child process - handle redirection and run command
                for (int i = 1; i < arg_count; i++) {
                    if (args[i] != NULL && (strcmp(args[i],"<") == 0 || strcmp(args[i],">") == 0 || strcmp(args[i],"2>") == 0)) {
                        if (i + 1 >= arg_count || args[i + 1] == NULL) {
                            fprintf(stderr, "Error: No file specified for redirection operator '%s'\n", args[i]);
                            exit(1);
                        }
                        
                        int file;
                        int flags = 0, fd = -1;
                        mode_t mode = 0644;
                        
                        if (strcmp(args[i],"<") == 0) {
                            flags = O_RDONLY;
                            fd = STDIN_FILENO;
                        } else if (strcmp(args[i],">") == 0) {
                            flags = O_WRONLY | O_CREAT | O_TRUNC;
                            fd = STDOUT_FILENO;
                        } else if (strcmp(args[i],"2>") == 0) {
                            flags = O_WRONLY | O_CREAT | O_TRUNC;
                            fd = STDERR_FILENO;
                        }
                        
                        file = open(args[i + 1], flags, mode);
                        if (file < 0) {
                            if (fd == STDIN_FILENO) {
                                fprintf(stderr, "cannot access %s: No such file or directory\n", args[i + 1]);
                            } else {
                                perror(args[i + 1]);
                            }
                            exit(-1);
                        }
                        
                        if (dup2(file, fd) < 0) {
                            perror("dup2");
                            close(file);
                            exit(1);
                        }
                        close(file);
                        
                        // Remove redirection from args
                        args[i] = NULL;
                        args[i + 1] = NULL;
                        i++;
                    }
                }
                
                execvp(args[0], args);
                printf("%s: command not found\n", args[0]);
                exit(127);
            } else if (pid > 0) {
                // Parent process - wait for child
                wait(&status);
                last_exit_status = WEXITSTATUS(status);
            } else {
                perror("fork");
                last_exit_status = 1;
            }
        }
    }
    return last_exit_status;
}