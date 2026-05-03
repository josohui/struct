#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE    100
#define MAX_SYMBOLS 100
#define MAX_PROGRAM 200
#define MEM_SIZE    4096

typedef struct { char label[20]; int address; } Symbol;
typedef struct { int location; char label[20]; char opcode[20]; char operand[20]; } Line;

Symbol symTable[MAX_SYMBOLS];
Line   program[MAX_PROGRAM];
int    symCount = 0;
int    lineCount = 0;
unsigned short memory[MEM_SIZE];



typedef struct { char name[8]; int opcode; } MRI_Entry;
MRI_Entry mriTable[] = {
    {"AND", 0}, {"ADD", 1}, {"LDA", 2}, {"STA", 3}, {"BUN", 4}, {"BSA", 5}, {"ISZ", 6}
};


typedef struct { char name[8]; unsigned short code; } NonMRI_Entry;
NonMRI_Entry nonMriTable[] = {
    {"CLA", 0x7800}, {"CLE", 0x7400}, {"CMA", 0x7200}, {"CME", 0x7100},
    {"CIR", 0x7080}, {"CIL", 0x7040}, {"INC", 0x7020}, {"SPA", 0x7010},
    {"SNA", 0x7008}, {"SZA", 0x7004}, {"SZE", 0x7002}, {"HLT", 0x7001},
    {"INP", 0xF800}, {"OUT", 0xF400}, {"SKI", 0xF200}, {"SKO", 0xF100},
    {"IEN", 0xF080}, {"IOF", 0xF040}
};



void trim(char* str) {
    int start = 0, end = strlen(str) - 1;
    while (isspace((unsigned char)str[start])) start++;
    while (end >= start && isspace((unsigned char)str[end])) { str[end] = '\0'; end--; }
    if (start > 0) memmove(str, str + start, strlen(str + start) + 1);
}

int searchSymbol(char* label) {
    for (int i = 0; i < symCount; i++) {
        if (strcmp(symTable[i].label, label) == 0) return symTable[i].address;
    }
    return -1;
}

void parseLine(char* line, Line* p) {
    p->label[0] = '\0'; p->opcode[0] = '\0'; p->operand[0] = '\0';
    trim(line);
    char* comma = strchr(line, ',');
    if (comma != NULL) {
        *comma = '\0'; strcpy(p->label, line); trim(p->label);
        sscanf(comma + 1, "%s %s", p->opcode, p->operand);
    }
    else {
        sscanf(line, "%s %s", p->opcode, p->operand);
    }
}



void generateMachineCode() {
    for (int i = 0; i < lineCount; i++) {
        Line* p = &program[i];
        if (strcmp(p->opcode, "ORG") == 0 || strcmp(p->opcode, "END") == 0) continue;


        if (strcmp(p->opcode, "DEC") == 0) {
            memory[p->location] = (unsigned short)(short)atoi(p->operand);
            continue;
        }
        if (strcmp(p->opcode, "HEX") == 0) {
            memory[p->location] = (unsigned short)strtol(p->operand, NULL, 16);
            continue;
        }


        int found = 0;
        for (int j = 0; j < 7; j++) {
            if (strcmp(p->opcode, mriTable[j].name) == 0) {
                int addr = searchSymbol(p->operand);
                if (addr == -1) addr = (int)strtol(p->operand, NULL, 16); 


                memory[p->location] = (unsigned short)((mriTable[j].opcode << 12) | (addr & 0x0FFF));
                found = 1; break;
            }
        }
        if (found) continue;

        for (int j = 0; j < 18; j++) {
            if (strcmp(p->opcode, nonMriTable[j].name) == 0) {
                memory[p->location] = nonMriTable[j].code;
                found = 1; break;
            }
        }

        if (!found) printf("Error: 알 수 없는 명령어 [%s] (위치: %03X)\n", p->opcode, p->location);
    }
}

void loadSymbolTable() {
    FILE* fp = fopen("symbol_table.txt", "r");
    if (fp == NULL) { printf("심볼 테이블 파일을 찾을 수 없습니다.\n"); exit(1); }
    char line[100];
    for (int i = 0; i < 3; i++) fgets(line, sizeof(line), fp);
    while (fgets(line, sizeof(line), fp)) {
        char label[20]; int addr;
        if (sscanf(line, "%s %X", label, &addr) == 2) {
            strcpy(symTable[symCount].label, label);
            symTable[symCount].address = addr;
            symCount++;
        }
    }
    fclose(fp);
}

int main() {
    loadSymbolTable();
    char filename[100];
    printf("처리할 ASM 파일명을 입력하세요: ");
    scanf("%s", filename);
    FILE* input = fopen(filename, "r");
    if (!input) { printf("File open error\n"); return 1; }

    int LC = 0;
    char line[MAX_LINE];
    while (fgets(line, MAX_LINE, input)) {
        trim(line); if (!strlen(line)) continue;
        parseLine(line, &program[lineCount]);
        if (strcmp(program[lineCount].opcode, "ORG") == 0)
            LC = (int)strtol(program[lineCount].operand, NULL, 16);
        program[lineCount].location = LC;
        if (strcmp(program[lineCount].opcode, "ORG") != 0 && strcmp(program[lineCount].opcode, "END") != 0) LC++;
        lineCount++;
    }
    fclose(input);

    generateMachineCode();

    printf("\n[16-bit Hexadecimal Code Generation]\n");
    printf("-----------------------------------\n");
    printf("%-10s %-15s\n", "Location", "Instruction");
    printf("-----------------------------------\n");
    for (int i = 0; i < lineCount; i++) {
        if (strcmp(program[i].opcode, "ORG") == 0 || strcmp(program[i].opcode, "END") == 0) continue;
        printf("%03X        %04X\n", program[i].location, memory[program[i].location]);
    }
    return 0;
}