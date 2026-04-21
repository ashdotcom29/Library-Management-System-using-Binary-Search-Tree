#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char name[50];
    char author[50];
    int available; // 1 = available, 0 = issued
    struct Book *left, *right;
};

struct Book* createBook(int id, char name[], char author[]) {
    struct Book* newBook = (struct Book*)malloc(sizeof(struct Book));
    newBook->id = id;
    strcpy(newBook->name, name);
    strcpy(newBook->author, author);
    newBook->available = 1;
    newBook->left = newBook->right = NULL;
    return newBook;
}

struct Book* insertBook(struct Book* root, int id, char name[], char author[]) {
    if (root == NULL)
        return createBook(id, name, author);

    if (id < root->id)
        root->left = insertBook(root->left, id, name, author);
    else if (id > root->id)
        root->right = insertBook(root->right, id, name, author);

    return root;
}

struct Book* searchBook(struct Book* root, int id) {
    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return searchBook(root->left, id);
    else
        return searchBook(root->right, id);
}

struct Book* findMin(struct Book* root) {
    while (root && root->left != NULL)
        root = root->left;
    return root;
}

struct Book* deleteBook(struct Book* root, int id) {
    if (root == NULL)
        return root;

    if (id < root->id)
        root->left = deleteBook(root->left, id);
    else if (id > root->id)
        root->right = deleteBook(root->right, id);
    else {
        if (root->left == NULL) {
            struct Book* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct Book* temp = root->left;
            free(root);
            return temp;
        }

        struct Book* temp = findMin(root->right);
        root->id = temp->id;
        strcpy(root->name, temp->name);
        strcpy(root->author, temp->author);
        root->available = temp->available;
        root->right = deleteBook(root->right, temp->id);
    }
    return root;
}

void displayBooks(struct Book* root) {
    if (root != NULL) {
        displayBooks(root->left);
        printf("\nBook ID: %d", root->id);
        printf("\nBook Name: %s", root->name);
        printf("\nAuthor: %s", root->author);
        printf("\nStatus: %s\n", root->available ? "Available" : "Issued");
        displayBooks(root->right);
    }
}

void issueReturnBook(struct Book* root, int id) {
    struct Book* book = searchBook(root, id);
    if (book == NULL) {
        printf("Book not found!\n");
        return;
    }

    if (book->available) {
        book->available = 0;
        printf("Book issued successfully!\n");
    } else {
        book->available = 1;
        printf("Book returned successfully!\n");
    }
}

int main() {
    struct Book* root = NULL;
    int choice, id;
    char name[50], author[50];

    while (1) {
        printf("\n--- Library Management System ---\n");
        printf("1. Add Book\n");
        printf("2. Search Book\n");
        printf("3. Delete Book\n");
        printf("4. Display All Books\n");
        printf("5. Issue/Return Book\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Book ID: ");
                scanf("%d", &id);
                printf("Enter Book Name: ");
                scanf(" %[^\n]", name);
                printf("Enter Author Name: ");
                scanf(" %[^\n]", author);
                root = insertBook(root, id, name, author);
                printf("Book added successfully!\n");
                break;

            case 2:
                printf("Enter Book ID to search: ");
                scanf("%d", &id);
                struct Book* found = searchBook(root, id);
                if (found)
                    printf("Book Found: %s by %s (%s)\n", found->name, found->author,
                           found->available ? "Available" : "Issued");
                else
                    printf("Book not found!\n");
                break;

            case 3:
                printf("Enter Book ID to delete: ");
                scanf("%d", &id);
                root = deleteBook(root, id);
                printf("Book deleted successfully!\n");
                break;

            case 4:
                printf("\nLibrary Books:\n");
                displayBooks(root);
                break;

            case 5:
                printf("Enter Book ID: ");
                scanf("%d", &id);
                issueReturnBook(root, id);
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }
}