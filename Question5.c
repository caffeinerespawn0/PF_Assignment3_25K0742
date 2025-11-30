#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **lines;
    int size;
    int capacity;
} Editor;

void fatal(const char *m) {
    perror(m);
    exit(1);
}

Editor initEditor() {
    Editor e;
    e.size = 0;
    e.capacity = 2;
    e.lines = malloc(e.capacity * sizeof(char*));
    if (!e.lines){
fatal("Memory error");
    }
    return e;
}

void grow(Editor *e) {
    if (e->size >= e->capacity) {
        e->capacity *= 2;
        char **t = realloc(e->lines, e->capacity * sizeof(char*));
        if (!t) fatal("Realloc error");
        e->lines = t;
    }
}

void insertLine(Editor *e, int index, const char *text) {
    if (index < 0 || index > e->size) {
        printf("Invalid index\n");
        return;
    }
    grow(e);
    for (int i = e->size; i > index; i--) e->lines[i] = e->lines[i - 1];
    e->lines[index] = malloc(strlen(text) + 1);
    if (!e->lines[index]) fatal("Line error");
    strcpy(e->lines[index], text);
    e->size++;
}

void deleteLine(Editor *e, int index) {
    if (index < 0 || index >= e->size) {
        printf("Invalid index\n");
        return;
    }
    free(e->lines[index]);
    for (int i = index; i < e->size - 1; i++) e->lines[i] = e->lines[i + 1];
    e->size--;
}

void printLines(Editor *e) {
    if (e->size == 0) {
        printf("No lines\n");
        return;
    }
    for (int i = 0; i < e->size; i++) printf("%d: %s", i, e->lines[i]);
}

void shrink(Editor *e) {
    char **t = realloc(e->lines, e->size * sizeof(char*));
    if (!t && e->size > 0) fatal("Shrink error");
    e->lines = t;
    e->capacity = e->size;
}

void save(Editor e, const char *name) {
    FILE *f = fopen(name, "w");
    if (!f) fatal("Save error");
    for (int i = 0; i < e.size; i++) fprintf(f, "%s", e.lines[i]);
    fclose(f);
}

void load(Editor *e, const char *name) {
    FILE *f = fopen(name, "r");
    if (!f) fatal("Load error");
    char buf[1000];
    while (fgets(buf, sizeof(buf), f)) insertLine(e, e->size, buf);
    fclose(f);
}

void freeAll(Editor *e) {
    for (int i = 0; i < e->size; i++) free(e->lines[i]);
    free(e->lines);
}

int main() {
    Editor e = initEditor();
    int choice, index;
    char text[1000], file[100];

    while (1) {
        printf("\nTEXT EDITOR\n");
        printf("1. Insert a line\n");
        printf("2. Delete a line\n");
        printf("3. Show all lines\n");
        printf("4. Shrink memory\n");
        printf("5. Save to file\n");
        printf("6. Load from file\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Enter position to insert: ");
            scanf("%d", &index);
            getchar();
            printf("Enter the text: ");
            fgets(text, sizeof(text), stdin);
            insertLine(&e, index, text);

        } else if (choice == 2) {
            printf("Enter index to delete: ");
            scanf("%d", &index);
            deleteLine(&e, index);

        } else if (choice == 3) {
            printLines(&e);

        } else if (choice == 4) {
            shrink(&e);
            printf("Memory shrunk\n");

        } else if (choice == 5) {
            printf("Enter filename to save: ");
            scanf("%s", file);
            save(e, file);
            printf("Saved\n");

        } else if (choice == 6) {
            printf("Enter filename to load: ");
            scanf("%s", file);
            load(&e, file);
            printf("Loaded\n");

        } else if (choice == 7) {
            freeAll(&e);
            break;

        } else {
            printf("Invalid choice\n");
        }
    }
    return 0;
}
