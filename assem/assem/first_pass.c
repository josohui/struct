#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE 100
#define MAX_SYMBOLS 100
#define MAX_PROGRAM 200

typedef struct {
    char label[20];
    int address;
} Symbol;

typedef struct {
    int location;
    char label[20];
    char opcode[20];
    char operand[20];
} Line;

Symbol symTable[MAX_SYMBOLS];
Line program[MAX_PROGRAM];

int symCount = 0;
int lineCount = 0;

void trim(char* str) {
    int start = 0;
    int end = strlen(str) - 1;

    while (isspace((unsigned char)str[start])) start++;

    while (end >= start && isspace((unsigned char)str[end])) {
        str[end] = '\0';
        end--;
    }

    if (start > 0) {
        memmove(str, str + start, strlen(str + start) + 1);
    }
}

int searchSymbol(char* label) {
    for (int i = 0; i < symCount; i++) {
        if (strcmp(symTable[i].label, label) == 0) {
            return symTable[i].address;
        }
    }
    return -1;
}

void addSymbol(char* label, int address) {
    if (searchSymbol(label) != -1) {
        printf("Error: duplicated label -> %s\n", label);
        exit(1);
    }

    strcpy(symTable[symCount].label, label);
    symTable[symCount].address = address;
    symCount++;
}

void parseLine(char* line, Line* p) {
    p->label[0] = '\0';
    p->opcode[0] = '\0';
    p->operand[0] = '\0';

    trim(line);

    char* comma = strchr(line, ',');

    if (comma != NULL) {
        *comma = '\0';
        strcpy(p->label, line);
        trim(p->label);

        char* rest = comma + 1;
        trim(rest);

        sscanf(rest, "%s %s", p->opcode, p->operand);
    }
    else {
        sscanf(line, "%s %s", p->opcode, p->operand);
    }
}

int hexToInt(char* str) {
    return (int)strtol(str, NULL, 16);
}

void printInputProgram() {
    printf("\nTABLE Assembly Language Program\n");
    printf("-----------------------------------\n");

    for (int i = 0; i < lineCount; i++) {
        if (strlen(program[i].label) > 0)
            printf("%-4s, ", program[i].label);
        else
            printf("      ");

        printf("%-5s", program[i].opcode);

        if (strlen(program[i].operand) > 0)
            printf("%s", program[i].operand);

        printf("\n");
    }
}

void printTranslatedProgram() {
    printf("\nTABLE Program with Symbolic Operation Codes\n");
    printf("-----------------------------------------------\n");
    printf("%-10s %-15s\n", "Location", "Instruction");
    printf("-----------------------------------------------\n");

    for (int i = 0; i < lineCount; i++) {
        if (strcmp(program[i].opcode, "ORG") == 0 ||
            strcmp(program[i].opcode, "END") == 0) {
            continue;
        }

        printf("%03X        ", program[i].location);

        if (strcmp(program[i].opcode, "DEC") == 0) {
            int value = atoi(program[i].operand);
            value = value & 0xFFFF;
            printf("%04X\n", value);
        }
        else if (strcmp(program[i].opcode, "HEX") == 0) {
            printf("%4s\n", program[i].operand);
        }
        else if (strlen(program[i].operand) > 0) {
            int addr = searchSymbol(program[i].operand);

            if (addr != -1)
                printf("%-5s %03X\n", program[i].opcode, addr);
            else
                printf("%-5s %s\n", program[i].opcode, program[i].operand);
        }
        else {
            printf("%s\n", program[i].opcode);
        }
    }
}

void saveSymbolTable() {
    FILE* fp = fopen("symbol_table.txt", "w");

    if (fp == NULL) {
        printf("symbol_table.txt file create error\n");
        return;
    }

    fprintf(fp, "Address Symbol Table\n");
    fprintf(fp, "--------------------\n");
    fprintf(fp, "Address Symbol\tHexadecimal Address\n");

    for (int i = 0; i < symCount; i++) {
        fprintf(fp, "%-14s\t%03X\n", symTable[i].label, symTable[i].address);
    }

    fclose(fp);
}
//int main() {
//    char filename[100];
//
//    printf("ASM 파일명을 입력하세요: ");
//    scanf("%s", filename);
//
//    FILE* input = fopen(filename, "r");
//
//    if (input == NULL) {
//        printf("file open error\n");
//        return 1;
//    }
//
//    int LC = 0;
//    char line[MAX_LINE];
//
//    while (fgets(line, MAX_LINE, input) != NULL) {
//        trim(line);
//
//        if (strlen(line) == 0) continue;
//
//        parseLine(line, &program[lineCount]);
//
//        if (strcmp(program[lineCount].opcode, "ORG") == 0) {
//            LC = hexToInt(program[lineCount].operand);
//            program[lineCount].location = LC;
//        }
//        else if (strcmp(program[lineCount].opcode, "END") == 0) {
//            program[lineCount].location = -1;
//            lineCount++;
//            break;
//        }
//        else {
//            program[lineCount].location = LC;
//
//            if (strlen(program[lineCount].label) > 0) {
//                addSymbol(program[lineCount].label, LC);
//            }
//
//            LC++;
//        }
//
//        lineCount++;
//    }
//
//    fclose(input);
//
//    printInputProgram();
//    printTranslatedProgram();
//    saveSymbolTable();
//
//    return 0;
//}

