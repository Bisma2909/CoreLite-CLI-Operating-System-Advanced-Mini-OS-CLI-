#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <signal.h>
#include <dirent.h> // For directory listing

#define MEMORY_SIZE 1024
#define MAX_PROCESSES 3
#define TIME_SLICE 2000 // Milliseconds for timer

volatile sig_atomic_t interrupt_flag = 0;

void read_from_file();
void display_date_time();
void simple_calculator();
void list_files_in_directory();
void process_management();
void memory_management();
void handle_interrupt(int signum);
void display_menu();
void process_function(int process_number);
void encrypt_file();
void decrypt_file();

void read_from_file() {
    char file_name[256];
    printf("Enter the file name to read: ");
    fgets(file_name, sizeof(file_name), stdin);
    file_name[strcspn(file_name, "\n")] = 0;

    FILE *file = fopen(file_name, "r");
    if (!file) {
        perror("Error opening file for reading");
        return;
    }

    printf("Reading from %s:\n", file_name);

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("%s", buffer);
    }

    fclose(file);
}

void display_date_time() {
    time_t now = time(NULL);
    char *time_str = ctime(&now);
    printf("Current date and time: %s", time_str);
}

void simple_calculator() {
    double num1, num2;
    char op;

    printf("Enter calculation (e.g., 5 + 3): ");
    scanf("%lf %c %lf", &num1, &op, &num2);
    getchar();

    switch (op) {
        case '+': printf("Result: %.2lf\n", num1 + num2); break;
        case '-': printf("Result: %.2lf\n", num1 - num2); break;
        case '*': printf("Result: %.2lf\n", num1 * num2); break;
        case '/': 
            if (num2 != 0) printf("Result: %.2lf\n", num1 / num2);
            else printf("Error: Division by zero\n");
            break;
        default: printf("Invalid operator\n");
    }
}

void list_files_in_directory() {
    DIR *directory;
    struct dirent *entry;

    directory = opendir(".");
    if (directory == NULL) {
        perror("Unable to open directory");
        return;
    }

    printf("Files in the current directory:\n");
    while ((entry = readdir(directory)) != NULL) {
        printf("%s\n", entry->d_name);
    }

    closedir(directory);
}

void process_management() {
    printf("Simulating process management...\n");

    for (int i = 0; i < MAX_PROCESSES; i++) {
        process_function(i + 1);
    }

    printf("All simulated processes have finished executing.\n");
}

void process_function(int process_number) {
    printf("Process %d started (Simulated).\n", process_number);

    clock_t start_time = clock();
    while ((clock() - start_time) < TIME_SLICE * CLOCKS_PER_SEC / 1000);

    printf("Process %d finished (Simulated).\n", process_number);
}

void memory_management() {
    printf("Simulating memory management...\n");

    for (int i = 0; i < MAX_PROCESSES; i++) {
        char *memory = (char *)malloc(MEMORY_SIZE);

        if (memory == NULL) {
            printf("Process %d: Memory allocation failed!\n", i + 1);
            return;
        }

        printf("Process %d: Memory allocated at %p\n", i + 1, (void *)memory);
        for (int j = 0; j < MEMORY_SIZE; j++) {
            memory[j] = 'A' + (j % 26);
        }

        printf("Process %d: Memory work complete. Deallocating memory...\n", i + 1);
        free(memory);
    }

    printf("Memory management simulation complete.\n");
}

void handle_interrupt(int signum) {
    interrupt_flag = 1;

    FILE *file = fopen("interrupt_log.txt", "a");
    if (file) {
        fprintf(file, "Interrupt signal (%d) received. Handling gracefully...\n", signum);
        fclose(file);
    }

    printf("\nInterrupt signal (%d) received. Handling gracefully...\n", signum);
}

void encrypt_file() {
    char file_name[256];
    printf("Enter the file name to encrypt: ");
    fgets(file_name, sizeof(file_name), stdin);
    file_name[strcspn(file_name, "\n")] = 0;

    FILE *file = fopen(file_name, "r+");
    if (!file) {
        perror("Error opening file for encryption");
        return;
    }

    int key;
    printf("Enter a numerical encryption code (key): ");
    scanf("%d", &key);
    getchar();

    char ch;
    printf("Encrypting file...\n");

    while ((ch = fgetc(file)) != EOF) {
        fseek(file, -1, SEEK_CUR);
        fputc(ch ^ key, file);
    }

    fclose(file);
    printf("File %s encrypted with key %d.\n", file_name, key);
}

void decrypt_file() {
    char file_name[256];
    printf("Enter the file name to decrypt: ");
    fgets(file_name, sizeof(file_name), stdin);
    file_name[strcspn(file_name, "\n")] = 0;

    FILE *file = fopen(file_name, "r+");
    if (!file) {
        perror("Error opening file for decryption");
        return;
    }

    int key;
    printf("Enter the decryption code (key): ");
    scanf("%d", &key);
    getchar();

    char ch;
    printf("Decrypting file...\n");

    while ((ch = fgetc(file)) != EOF) {
        fseek(file, -1, SEEK_CUR);
        fputc(ch ^ key, file);
    }

    fclose(file);
    printf("File %s decrypted with key %d.\n", file_name, key);
}

void display_menu() {
    printf("\nMini OS Command Line Interface\n");

    printf("Commands:\n");
    printf("1. list       - List files in directory\n");
    printf("2. read       - Read from a file\n");
    printf("3. encrypt    - Encrypt a file\n");
    printf("4. decrypt    - Decrypt a file\n");
    printf("5. process    - Manage processes\n");
    printf("6. memory     - Manage memory\n");
    printf("7. datetime   - Display current date and time\n");
    printf("8. calculator - Simple calculator\n");
    printf("9. exit       - Exit the CLI\n");
    printf("Enter command: ");
}

int main() {
    if (signal(SIGINT, handle_interrupt) == SIG_ERR) {
        perror("Error setting up signal handler");
        exit(1);
    }

    char command[256];
    int running = 1;

    while (running) {
        display_menu();
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "read") == 0) {
            read_from_file();
        } else if (strcmp(command, "datetime") == 0) {
            display_date_time();
        } else if (strcmp(command, "calculator") == 0) {
            simple_calculator();
        } else if (strcmp(command, "list") == 0) {
            list_files_in_directory();
        } else if (strcmp(command, "process") == 0) {
            process_management();
        } else if (strcmp(command, "memory") == 0) {
            memory_management();
        } else if (strcmp(command, "encrypt") == 0) {
            encrypt_file();
        } else if (strcmp(command, "decrypt") == 0) {
            decrypt_file();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Mini OS CLI.\n");
            running = 0;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}

