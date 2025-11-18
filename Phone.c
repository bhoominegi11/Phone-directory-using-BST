#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for each node in the BST
struct Node {
    char name[50];
    char phone[15];
    struct Node *left, *right;
};

// Function to create a new node
struct Node* createNode(char name[], char phone[]) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->name, name);
    strcpy(newNode->phone, phone);
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Function to insert a new contact
struct Node* insert(struct Node* root, char name[], char phone[]) {
    if (root == NULL)
        return createNode(name, phone);

    if (strcmp(name, root->name) < 0)
        root->left = insert(root->left, name, phone);
    else if (strcmp(name, root->name) > 0)
        root->right = insert(root->right, name, phone);
    else
        printf("\nContact with name %s already exists!\n", name);

    return root;
}

// Function to search a contact by name
struct Node* search(struct Node* root, char name[]) {
    if (root == NULL || strcmp(root->name, name) == 0)
        return root;

    if (strcmp(name, root->name) < 0)
        return search(root->left, name);

    return search(root->right, name);
}

// Function for inorder traversal (to display directory)
void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("Name: %-15s Phone: %s\n", root->name, root->phone);
        inorder(root->right);
    }
}

// Function to find the minimum node (for delete operation)
struct Node* findMin(struct Node* root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

// Function to delete a contact by name
struct Node* deleteContact(struct Node* root, char name[]) {
    if (root == NULL)
        return root;

    if (strcmp(name, root->name) < 0)
        root->left = deleteContact(root->left, name);
    else if (strcmp(name, root->name) > 0)
        root->right = deleteContact(root->right, name);
    else {
        // Node with one child or no child
        if (root->left == NULL) {
            struct Node* temp = root->right;
            free(root);
            return temp;
        } 
        else if (root->right == NULL) {
            struct Node* temp = root->left;
            free(root);
            return temp;
        }

        // Node with two children
        struct Node* temp = findMin(root->right);
        strcpy(root->name, temp->name);
        strcpy(root->phone, temp->phone);
        root->right = deleteContact(root->right, temp->name);
    }
    return root;
}

int main() {
    struct Node* root = NULL;
    int choice;
    char name[50], phone[15];

    do {
        printf("\n---- Phone Directory (BST) ----\n");
        printf("1. Add Contact\n");
        printf("2. Search Contact\n");
        printf("3. Delete Contact\n");
        printf("4. Display All Contacts\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear input buffer

        switch (choice) {
            case 1:
                printf("Enter Name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0'; // remove newline
                printf("Enter Phone: ");
                fgets(phone, sizeof(phone), stdin);
                phone[strcspn(phone, "\n")] = '\0';
                root = insert(root, name, phone);
                break;

            case 2:
                printf("Enter Name to Search: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                struct Node* result = search(root, name);
                if (result != NULL)
                    printf("Contact Found -> Name: %s, Phone: %s\n", result->name, result->phone);
                else
                    printf("Contact not found!\n");
                break;

            case 3:
                printf("Enter Name to Delete: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                root = deleteContact(root, name);
                break;

            case 4:
                printf("\n--- Phone Directory ---\n");
                inorder(root);
                break;

            case 5:
                printf("Exiting... Thank you!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 5);

    return 0;
}
