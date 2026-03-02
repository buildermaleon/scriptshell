/*
 * ScriptShell - Interactive shell with smart completion and macros
 * 
 * Features:
 * - Smart tab completion
 * - Recording macros
 * - Built-in commands
 * - History navigation
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_INPUT 4096
#define MAX_ARGS 128
#define MAX_MACROS 64
#define MAX_HISTORY 1000

// Color codes
#define COLOR_RESET   "\033[0m"
#define COLOR_PROMPT  "\033[1;32m"  // Green
#define COLOR_ERROR   "\033[1;31m"  // Red
#define COLOR_INFO    "\033[1;36m"  // Cyan
#define COLOR_CMD    "\033[1;33m"  // Yellow

// Macro structure
typedef struct {
    char name[64];
    char command[MAX_INPUT];
} Macro;

// Global state
static Macro macros[MAX_MACROS];
static int macro_count = 0;
static int running = 1;

// Signal handler
void sigint_handler(int sig) {
    printf("\n");
    rl_on_new_line();
    rl_redisplay();
}

// Print banner
void print_banner() {
    printf(COLOR_INFO);
    printf("╔═══════════════════════════════════════════════════════════╗\n");
    printf("║              ScriptShell v1.0.0                     ║\n");
    printf("║     Interactive Shell with Smart Completion          ║\n");
    printf("║                    (C) 2026                         ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n");
    printf(COLOR_RESET);
}

// Print help
void print_help() {
    printf(COLOR_INFO);
    printf("\
Built-in Commands:\n\
  help              - Show this help\n\
  exit/quit        - Exit the shell\n\
  cd <dir>          - Change directory\n\
  pwd               - Print working directory\n\
  ls [opts]         - List directory contents\n\
  macro list        - List all macros\n\
  macro save <name> - Save last command as macro\n\
  macro run <name>  - Run a macro\n\
  macro del <name>  - Delete a macro\n\
  clear             - Clear screen\n\
  history           - Show command history\n\
\n\
Shortcuts:\n\
  Tab              - Auto-complete\n\
  Ctrl+C           - Cancel input\n\
  Ctrl+D           - Exit shell\n\
  Ctrl+R           - Search history\n\
  Up/Down          - History navigation\n\n");
    printf(COLOR_RESET);
}

// Built-in commands
int builtin_cd(char **args) {
    if (args[1] == NULL) {
        chdir(getenv("HOME"));
    } else {
        if (chdir(args[1]) != 0) {
            fprintf(stderr, COLOR_ERROR "cd: %s: %s\n" COLOR_RESET, 
                    args[1], strerror(errno));
            return 1;
        }
    }
    return 0;
}

int builtin_pwd(char **args) {
    char cwd[MAX_INPUT];
    if (getcwd(cwd, sizeof(cwd)) {
        printf("%s\n", cwd);
    }
    return 0;
}

int builtin_exit(char **args) {
    running = 0;
    return 0;
}

int builtin_clear(char **args) {
    printf("\033[2J\033[H");
    return 0;
}

int builtin_help(char **args) {
    print_help();
    return 0;
}

int builtin_history(char **args) {
    HIST_ENTRY **history = history_list();
    if (history) {
        for (int i = 0; history[i]; i++) {
            printf("%4d  %s\n", i + 1, history[i]->line);
        }
    }
    return 0;
}

int builtin_macro_list(char **args) {
    if (macro_count == 0) {
        printf("No macros defined.\n");
        return 0;
    }
    
    printf("Defined macros:\n");
    for (int i = 0; i < macro_count; i++) {
        printf("  %-16s %s\n", macros[i].name, macros[i].command);
    }
    return 0;
}

int builtin_macro_save(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, COLOR_ERROR "Usage: macro save <name>\n" COLOR_RESET);
        return 1;
    }
    
    if (macro_count >= MAX_MACROS) {
        fprintf(stderr, COLOR_ERROR "Maximum macros reached\n" COLOR_RESET);
        return 1;
    }
    
    // Get last command from history
    HIST_ENTRY *last = history_get(history_length);
    if (!last) {
        fprintf(stderr, COLOR_ERROR "No command to save\n" COLOR_RESET);
        return 1;
    }
    
    strncpy(macros[macro_count].name, args[1], sizeof(macros[macro_count].name) - 1);
    strncpy(macros[macro_count].command, last->line, sizeof(macros[macro_count].command) - 1);
    macro_count++;
    
    printf("Macro '%s' saved: %s\n", args[1], last->line);
    return 0;
}

int builtin_macro_run(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, COLOR_ERROR "Usage: macro run <name>\n" COLOR_RESET);
        return 1;
    }
    
    for (int i = 0; i < macro_count; i++) {
        if (strcmp(macros[i].name, args[1]) == 0) {
            printf("Running macro '%s': %s\n", args[1], macros[i].command);
            
            // Execute the macro command
            int result = system(macros[i].command);
            return WIFEXITED(result) ? WEXITSTATUS(result) : 1;
        }
    }
    
    fprintf(stderr, COLOR_ERROR "Macro '%s' not found\n" COLOR_RESET, args[1]);
    return 1;
}

int builtin_macro_del(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, COLOR_ERROR "Usage: macro del <name>\n" COLOR_RESET);
        return 1;
    }
    
    for (int i = 0; i < macro_count; i++) {
        if (strcmp(macros[i].name, args[1]) == 0) {
            // Shift remaining macros
            for (int j = i; j < macro_count - 1; j++) {
                macros[j] = macros[j + 1];
            }
            macro_count--;
            printf("Macro '%s' deleted.\n", args[1]);
            return 0;
        }
    }
    
    fprintf(stderr, COLOR_ERROR "Macro '%s' not found\n" COLOR_RESET, args[1]);
    return 1;
}

// Execute command
int execute_command(char *input) {
    char *args[MAX_ARGS];
    char *token;
    int arg_count = 0;
    
    // Tokenize
    token = strtok(input, " \t\n");
    while (token && arg_count < MAX_ARGS - 1) {
        args[arg_count++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[arg_count] = NULL;
    
    if (arg_count == 0) return 0;
    
    // Built-in commands
    if (strcmp(args[0], "cd") == 0) return builtin_cd(args);
    if (strcmp(args[0], "pwd") == 0) return builtin_pwd(args);
    if (strcmp(args[0], "exit") == 0) return builtin_exit(args);
    if (strcmp(args[0], "quit") == 0) return builtin_exit(args);
    if (strcmp(args[0], "clear") == 0) return builtin_clear(args);
    if (strcmp(args[0], "help") == 0) return builtin_help(args);
    if (strcmp(args[0], "history") == 0) return builtin_history(args);
    
    // Macro commands
    if (strcmp(args[0], "macro") == 0) {
        if (args[1] == NULL) return builtin_macro_list(args);
        if (strcmp(args[1], "list") == 0) return builtin_macro_list(args);
        if (strcmp(args[1], "save") == 0) return builtin_macro_save(args);
        if (strcmp(args[1], "run") == 0) return builtin_macro_run(args);
        if (strcmp(args[1], "del") == 0) return builtin_macro_del(args);
        fprintf(stderr, COLOR_ERROR "Unknown macro command: %s\n" COLOR_RESET, args[1]);
        return 1;
    }
    
    // External command - fork and execute
    pid_t pid = fork();
    
    if (pid == 0) {
        // Child process
        execvp(args[0], args);
        fprintf(stderr, COLOR_ERROR "%s: command not found\n" COLOR_RESET, args[0]);
        exit(127);
    } else if (pid > 0) {
        // Parent process - wait for child
        int status;
        waitpid(pid, &status, 0);
        return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
    } else {
        fprintf(stderr, COLOR_ERROR "Fork failed\n" COLOR_RESET);
        return 1;
    }
    
    return 0;
}

// Main loop
void run_shell() {
    char *input;
    char prompt[MAX_INPUT];
    
    // Setup readline
    rl_initialize();
    using_history();
    stifle_history(MAX_HISTORY);
    
    // Setup signal handler
    signal(SIGINT, sigint_handler);
    
    while (running && (input = readline(COLOR_PROMPT "scriptshell> " COLOR_RESET))) {
        // Add to history if not empty
        if (*input) {
            add_history(input);
        }
        
        // Execute command
        execute_command(input);
        
        free(input);
    }
    
    printf("\nGoodbye!\n");
}

int main(int argc, char *argv[]) {
    print_banner();
    printf("\nType 'help' for available commands.\n\n");
    
    run_shell();
    
    return 0;
}
