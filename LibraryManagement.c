
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ================== BOOK (BST) ==================

typedef struct Book
{
    int id;
    char title[100];
    int available;
    int borrowedBy;
    struct Book *left, *right;
} Book;

Book *root = NULL;
int bookCounter = 7;

// ================== PASSWORD ==================

#define LIB_PASSWORD "admin123"

// ================== BOOK FUNCTIONS ==================

Book *createBook(int id, char title[])
{
    Book *n = (Book *)malloc(sizeof(Book));
    n->id = id;
    strcpy(n->title, title);
    n->available = 1;
    n->borrowedBy = -1;
    n->left = n->right = NULL;
    return n;
}

Book *insertBook(Book *root, int id, char title[])
{
    if (!root)
        return createBook(id, title);

    if (id == root->id)
        return root;

    if (id < root->id)
        root->left = insertBook(root->left, id, title);
    else
        root->right = insertBook(root->right, id, title);

    return root;
}

Book *searchBook(Book *root, int id)
{
    if (!root || root->id == id)
        return root;

    if (id < root->id)
        return searchBook(root->left, id);

    return searchBook(root->right, id);
}

void displayBooks(Book *root)
{
    if (root)
    {
        displayBooks(root->left);

        printf("ID: %d | %s | %s",
               root->id, root->title,
               root->available ? "Available" : "Borrowed");

        if (!root->available)
            printf(" (By %d)", root->borrowedBy);

        printf("\n");

        displayBooks(root->right);
    }
}

// ================== STACK ==================

typedef struct Stack
{
    int id;
    struct Stack *next;
} Stack;

Stack *top = NULL;

int exists(int id)
{
    Stack *t = top;

    while (t)
    {
        if (t->id == id)
            return 1;

        t = t->next;
    }

    return 0;
}

void pushEntry(int id)
{
    if (exists(id))
        return;

    Stack *n = (Stack *)malloc(sizeof(Stack));
    n->id = id;
    n->next = top;
    top = n;
}

int countStudents()
{
    int c = 0;
    Stack *t = top;

    while (t)
    {
        c++;
        t = t->next;
    }

    return c;
}

// ================== QUEUE ==================

typedef struct Request
{
    int sid;
    char name[100];
    struct Request *next;
} Request;

Request *front = NULL, *rear = NULL;

void enqueue(int sid, char name[])
{
    Request *n = (Request *)malloc(sizeof(Request));
    n->sid = sid;
    strcpy(n->name, name);
    n->next = NULL;

    if (!rear)
        front = rear = n;
    else
    {
        rear->next = n;
        rear = n;
    }
}

void viewRequests()
{
    Request *t = front;

    if (!t)
    {
        printf("No requests.\n");
        return;
    }

    while (t)
    {
        printf("Student %d requested: %s\n", t->sid, t->name);
        t = t->next;
    }
}

void processRequest()
{
    if (!front)
    {
        printf("No requests to process.\n");
        return;
    }

    Request *t = front;

    printf("Approved: %s added to library\n", t->name);

    root = insertBook(root, bookCounter++, t->name);

    front = front->next;
    free(t);

    if (!front)
        rear = NULL;
}

// ================== BORROW ==================

typedef struct Borrow
{
    int sid, bid, returned;
    struct Borrow *next;
} Borrow;

Borrow *borrowList = NULL;

void addBorrow(int sid, int bid)
{
    Borrow *n = (Borrow *)malloc(sizeof(Borrow));

    n->sid = sid;
    n->bid = bid;
    n->returned = 0;
    n->next = borrowList;

    borrowList = n;
}

void markReturn(int sid, int bid)
{
    Borrow *t = borrowList;

    while (t)
    {
        if (t->sid == sid && t->bid == bid && t->returned == 0)
        {
            t->returned = 1;
            return;
        }

        t = t->next;
    }
}

void borrowBook(int sid, int id)
{
    Book *b = searchBook(root, id);

    if (!b)
    {
        printf("Book not found!\n");
        return;
    }

    if (!b->available)
    {
        printf("Already borrowed by Student %d\n", b->borrowedBy);
        return;
    }

    b->available = 0;
    b->borrowedBy = sid;

    addBorrow(sid, id);

    printf("Book borrowed!\n");
}

void returnBook(int sid, int id)
{
    Book *b = searchBook(root, id);

    if (!b)
    {
        printf("Book not found!\n");
        return;
    }

    if (b->available)
    {
        printf("Book already in library!\n");
        return;
    }

    if (b->borrowedBy != sid)
    {
        printf("You did not borrow this book!\n");
        return;
    }

    b->available = 1;
    b->borrowedBy = -1;

    markReturn(sid, id);

    printf("Returned!\n");
}

void viewBorrowStatus()
{
    Borrow *t = borrowList;

    if (!t)
    {
        printf("No borrow records.\n");
        return;
    }

    while (t)
    {
        printf("Student %d | Book %d | %s\n",
               t->sid, t->bid,
               t->returned ? "Returned" : "Not Returned");

        t = t->next;
    }
}

// ================== STUDENT ==================

void studentMenu(int sid)
{
    int ch, id;
    char name[100];

    pushEntry(sid);

    while (1)
    {
        printf("\n===== STUDENT MENU =====\n");
        printf("1.View 2.Search 3.Borrow 4.Return 5.Request\n6.Exit\n");

        printf("Enter choice: ");

        if (scanf("%d", &ch) != 1)
        {
            while (getchar() != '\n')
                ;
            continue;
        }

        switch (ch)
        {
            case 1:
                displayBooks(root);
                break;

            case 2:
                printf("ID: ");
                scanf("%d", &id);

                {
                    Book *b = searchBook(root, id);

                    if (b)
                        printf("%s\n", b->title);
                    else
                        printf("Not found\n");
                }
                break;

            case 3:
                printf("ID: ");
                scanf("%d", &id);
                borrowBook(sid, id);
                break;

            case 4:
                printf("ID: ");
                scanf("%d", &id);
                returnBook(sid, id);
                break;

            case 5:
                printf("Book name: ");

                while (getchar() != '\n')
                    ;

                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;

                enqueue(sid, name);
                break;

            case 6:
                return;
        }
    }
}

// ================== ADMIN ==================

void adminMenu()
{
    int ch;

    while (1)
    {
        printf("\n===== LIBRARIAN MENU =====\n");
        printf("1.View Requests\n2.Process Request\n3.Count Students\n4.Borrow Status\n5.Exit\n");

        printf("Enter choice: ");

        if (scanf("%d", &ch) != 1)
        {
            while (getchar() != '\n')
                ;
            continue;
        }

        switch (ch)
        {
            case 1:
                viewRequests();
                break;

            case 2:
                processRequest();
                break;

            case 3:
                printf("Students inside: %d\n", countStudents());
                break;

            case 4:
                viewBorrowStatus();
                break;

            case 5:
                return;
        }
    }
}

// ================== MAIN ==================

int main()
{
    int ch, id;
    char password[50];

    root = insertBook(root, 1, "C");
    root = insertBook(root, 2, "DSA");
    root = insertBook(root, 3, "Algo");
    root = insertBook(root, 4, "Ai");
    root = insertBook(root, 5, "Js");
    root = insertBook(root, 6, "Html");

    while (1)
    {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1.Student\n2.Librarian\n3.Exit\n");

        printf("Choice: ");

        if (scanf("%d", &ch) != 1)
        {
            while (getchar() != '\n')
                ;
            continue;
        }

        switch (ch)
        {
            case 1:
                printf("Student ID: ");
                scanf("%d", &id);
                studentMenu(id);
                break;

            case 2:
                printf("Enter Password: ");
                scanf("%49s", password);

                if (strcmp(password, LIB_PASSWORD) == 0)
                {
                    adminMenu();
                }
                else
                {
                    printf("Wrong password!\n");
                }
                break;

            case 3:
                exit(0);
        }
    }

    return 0;
}