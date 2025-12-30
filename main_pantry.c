#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME 50

typedef struct {
    int id;
    char name[MAX_NAME];
    int quantity;
    float cost;
} Item;

void get_user_input(char *buffer, int size) {
    if(fgets(buffer, size, stdin) != NULL){
        size_t len = strlen(buffer); // dog length = 4(with \n) buffer[4 - 1] \n
        if (len > 0 && buffer[len - 1] == '\n'){
            buffer[len - 1] = '\0';
        }
    } 
    
}

int readRow(FILE *fp, char *buffer, int size) {
    int ch;
    int i = 0;
    while((ch = fgetc(fp)) != EOF && i < size - 1) {
        if (ch == '\n') break;
        buffer[i] = ch;
        i++;
    }

    buffer[i] = '\0';

    if(i == 0 && ch == EOF) {
        return -1;
    }
    
    return i;
}


void initialize() {
    FILE *file = fopen("pantry.csv", "r");
    if(file != NULL) {
        fclose(file);
        return;
    }
    file = fopen("pantry.csv", "w");
    if(file != NULL){
        char row_one[21] = "id,name,quanity,cost\0";
        fprintf(file, "%s\n", row_one);
        fclose(file);
    }

}

int calculateNextId(FILE* pantry) {
   char buffer[62]; 
   int num = 0;
   while(readRow(pantry, buffer, 62) != -1) {
       int id = atoi(buffer);
       if (id > num) num = id;
   }
   return num + 1;
}

void update(int id, bool delete) {
   FILE* pantry = fopen("pantry.csv", "r");  
   FILE* tempFile = fopen("tempFile.csv", "w");
   if(tempFile == NULL || pantry == NULL){
        perror("fopen");
        return;
   }
   char headerBuffer[100];
   if(fgets(headerBuffer, 100, pantry) != NULL) {
       fprintf(tempFile, "%s", headerBuffer);
   }
   char tempBuffer[100];
   int ch;
   if(delete) {
       while(fgets(tempBuffer, 100, pantry) != NULL) {
           int currentId = atoi(tempBuffer);
           if(currentId != id) {
               fprintf(tempFile, "%s", tempBuffer);
           } else {
               printf("Deleting currentId %d", currentId);
           }
       }
   } else {
       while(fgets(tempBuffer, 100, pantry) != NULL) {
           int currentId = atoi(tempBuffer);
           if(currentId != id) {
               fprintf(tempFile, "%s", tempBuffer);
           } else {
               Item* item = malloc(sizeof(Item));
               char numBuffer[50];
               if(item == NULL) {
                   perror("malloc");
               }
               printf("What is the name of the new item?\n");
               get_user_input(item->name, MAX_NAME);
               printf("How many do we have?\n");
               get_user_input(numBuffer, 50);
               item->quantity = atoi(numBuffer);
               printf("Price of each?\n");
               get_user_input(numBuffer, 50);
               item->cost = strtof(numBuffer, NULL);
               item->id = currentId;
               fprintf(tempFile, "%d, %s, %d, %.2f\n", item->id, item->name, item->quantity, item->cost);
           }
       }
   }

   fclose(pantry);
   fclose(tempFile);
   remove("pantry.csv");
   rename("tempFile.csv", "pantry.csv");
}

void add() {
   FILE * pantry = fopen("pantry.csv", "a+");
   Item* item = malloc(sizeof(Item));
   char numBuffer[50];
   if(item == NULL) {
       perror("malloc");
   }
   printf("What is the name of the new item?\n");
   get_user_input(item->name, MAX_NAME);
   printf("How many do we have?\n");
   get_user_input(numBuffer, 50);
   item->quantity = atoi(numBuffer);
   printf("Price of each?\n");
   get_user_input(numBuffer, 50);
   item->cost = strtof(numBuffer, NULL);
   item->id = calculateNextId(pantry);
   fprintf(pantry, "%d, %s, %d, %.2f\n", item->id, item->name, item->quantity, item->cost);
   free(item);
   fclose(pantry);
}

void view() {
    FILE* pantry = fopen("pantry.csv", "r"); 
    if(pantry == NULL) {
        perror("fopen");
    }
    int c;
    while((c = fgetc(pantry)) != EOF){
        if(c == '\n') {
            puts("");
        } else if (c == ',') {
            printf(" ");
        } else {
            printf("%c", c);
        }
    }
    fclose(pantry);
}

int main() {
    initialize();
    int option;
    do {
        char numBuffer[10];
        puts("Which operation would you like to do?");
        printf("1: View All\n2: Add Item\n3: Update Item\n4: Remove Item\n0: Exit\n");
        puts("Enter choice: ");
        get_user_input(numBuffer, 10);
        option = atoi(numBuffer);
        switch (option) {
            case 1:
                view();
                break;
            case 2:
                add();
                break;
            case 3:
                puts("Enter Id of item you would like to update");
                get_user_input(numBuffer, 10);
                update(atoi(numBuffer), false);
                break;
            case 4:
                puts("Enter Id of item you would like to delete");
                get_user_input(numBuffer, 10);
                update(atoi(numBuffer), true);
               break;
            case 0:
                puts("Exiting...");
                break;
            default:
                puts("Invalid Option");
                break;
        }
    } while(option != 0);
}
