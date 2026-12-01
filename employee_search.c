#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NAME_LEN 50
#define DEPT_LEN 30
#define FILE_NAME "employees.txt"

typedef struct Employee {
    int    id;
    char   name[NAME_LEN];
    char   dept[DEPT_LEN];
    double salary;
} Employee;

typedef struct Node {
    Employee     data;
    struct Node *left;
    struct Node *right;
} Node;

/* ---------- helpers ---------- */

static void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

static int read_int(const char *prompt) {
    int v;
    printf("%s", prompt);
    while (scanf("%d", &v) != 1) {
        clear_input();
        printf("Invalid input. %s", prompt);
    }
    clear_input();
    return v;
}

static double read_double(const char *prompt) {
    double v;
    printf("%s", prompt);
    while (scanf("%lf", &v) != 1) {
        clear_input();
        printf("Invalid input. %s", prompt);
    }
    clear_input();
    return v;
}

static void read_line(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

static void print_header(void) {
    printf("\n%-8s %-25s %-18s %-12s\n", "ID", "Name", "Department", "Salary");
    printf("-------------------------------------------------------------------\n");
}

static void print_employee(const Employee *e) {
    printf("%-8d %-25s %-18s %-12.2f\n", e->id, e->name, e->dept, e->salary);
}

static int str_contains_ci(const char *text, const char *pattern) {
    size_t n = strlen(text), m = strlen(pattern);
    if (m == 0) return 1;
    for (size_t i = 0; i + m <= n; i++) {
        size_t j = 0;
        while (j < m && tolower((unsigned char)text[i + j]) ==
                        tolower((unsigned char)pattern[j])) j++;
        if (j == m) return 1;
    }
    return 0;
}

/* ---------- BST operations ---------- */

Node *create_node(Employee e) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    n->data  = e;
    n->left  = n->right = NULL;
    return n;
}

/* returns new root; sets *ok = 0 if the ID already exists */
Node *insert(Node *root, Employee e, int *ok) {
    if (root == NULL) { *ok = 1; return create_node(e); }
    if (e.id < root->data.id)       root->left  = insert(root->left,  e, ok);
    else if (e.id > root->data.id)  root->right = insert(root->right, e, ok);
    else                            *ok = 0;            /* duplicate */
    return root;
}

Node *bst_search(Node *root, int id) {
    while (root != NULL) {
        if (id == root->data.id) return root;
        root = (id < root->data.id) ? root->left : root->right;
    }
    return NULL;
}

Node *min_node(Node *root) {
    while (root && root->left) root = root->left;
    return root;
}

Node *delete_node(Node *root, int id, int *found) {
    if (root == NULL) return NULL;
    if (id < root->data.id) {
        root->left = delete_node(root->left, id, found);
    } else if (id > root->data.id) {
        root->right = delete_node(root->right, id, found);
    } else {
        *found = 1;
        if (root->left == NULL) {
            Node *t = root->right; free(root); return t;
        }
        if (root->right == NULL) {
            Node *t = root->left;  free(root); return t;
        }
        Node *succ = min_node(root->right);      /* inorder successor */
        root->data = succ->data;
        int dummy = 0;
        root->right = delete_node(root->right, succ->data.id, &dummy);
    }
    return root;
}

void inorder(Node *root) {
    if (!root) return;
    inorder(root->left);
    print_employee(&root->data);
    inorder(root->right);
}

int count_nodes(Node *root) {
    return root ? 1 + count_nodes(root->left) + count_nodes(root->right) : 0;
}

int height(Node *root) {
    if (!root) return 0;
    int l = height(root->left), r = height(root->right);
    return 1 + (l > r ? l : r);
}

void free_tree(Node *root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

/* ---------- Binary search on sorted array ---------- */

/* fills arr with employees in sorted order (inorder), returns next index */
int tree_to_array(Node *root, Employee *arr, int idx) {
    if (!root) return idx;
    idx = tree_to_array(root->left, arr, idx);
    arr[idx++] = root->data;
    return tree_to_array(root->right, arr, idx);
}

/* returns index of id in arr[0..n-1], or -1. Also reports number of steps. */
int binary_search(const Employee *arr, int n, int id, int *steps) {
    int low = 0, high = n - 1;
    *steps = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        (*steps)++;
        if (arr[mid].id == id)      return mid;
        else if (arr[mid].id < id)  low  = mid + 1;
        else                        high = mid - 1;
    }
    return -1;
}

/* ---------- Search by name (traversal, O(n)) ---------- */

int search_by_name(Node *root, const char *key, int *printed_header) {
    if (!root) return 0;
    int found = search_by_name(root->left, key, printed_header);
    if (str_contains_ci(root->data.name, key)) {
        if (!*printed_header) { print_header(); *printed_header = 1; }
        print_employee(&root->data);
        found++;
    }
    found += search_by_name(root->right, key, printed_header);
    return found;
}

/* ---------- File handling ---------- */

void save_rec(Node *root, FILE *fp) {
    if (!root) return;
    save_rec(root->left, fp);
    fprintf(fp, "%d|%s|%s|%.2f\n", root->data.id, root->data.name,
            root->data.dept, root->data.salary);
    save_rec(root->right, fp);
}

void save_to_file(Node *root) {
    FILE *fp = fopen(FILE_NAME, "w");
    if (!fp) { printf("Could not open %s for writing.\n", FILE_NAME); return; }
    save_rec(root, fp);
    fclose(fp);
    printf("Saved %d record(s) to %s\n", count_nodes(root), FILE_NAME);
}

Node *load_from_file(Node *root) {
    FILE *fp = fopen(FILE_NAME, "r");
    if (!fp) return root;                       /* first run: no file */
    char line[200];
    int loaded = 0;
    while (fgets(line, sizeof(line), fp)) {
        Employee e;
        line[strcspn(line, "\n")] = '\0';
        char *id = strtok(line, "|");
        char *nm = strtok(NULL, "|");
        char *dp = strtok(NULL, "|");
        char *sl = strtok(NULL, "|");
        if (!id || !nm || !dp || !sl) continue;
        e.id = atoi(id);
        strncpy(e.name, nm, NAME_LEN - 1); e.name[NAME_LEN - 1] = '\0';
        strncpy(e.dept, dp, DEPT_LEN - 1); e.dept[DEPT_LEN - 1] = '\0';
        e.salary = atof(sl);
        int ok;
        root = insert(root, e, &ok);
        if (ok) loaded++;
    }
    fclose(fp);
    printf("Loaded %d record(s) from %s\n", loaded, FILE_NAME);
    return root;
}

/* ---------- Menu actions ---------- */

Node *add_employee(Node *root) {
    Employee e;
    e.id = read_int("Enter Employee ID      : ");
    read_line("Enter Name             : ", e.name, NAME_LEN);
    read_line("Enter Department       : ", e.dept, DEPT_LEN);
    e.salary = read_double("Enter Salary           : ");

    int ok = 0;
    root = insert(root, e, &ok);
    if (ok) printf("Employee added successfully.\n");
    else    printf("Employee ID %d already exists!\n", e.id);
    return root;
}

void search_id_bst(Node *root) {
    int id = read_int("Enter Employee ID to search (BST): ");
    Node *n = bst_search(root, id);
    if (n) { print_header(); print_employee(&n->data); }
    else   printf("Employee with ID %d not found.\n", id);
}

void search_id_binary(Node *root) {
    int n = count_nodes(root);
    if (n == 0) { printf("No records available.\n"); return; }

    Employee *arr = (Employee *)malloc(n * sizeof(Employee));
    if (!arr) { printf("Memory allocation failed!\n"); return; }
    tree_to_array(root, arr, 0);               /* sorted by ID */

    int id = read_int("Enter Employee ID to search (Binary Search): ");
    int steps;
    int pos = binary_search(arr, n, id, &steps);
    if (pos >= 0) {
        print_header(); print_employee(&arr[pos]);
        printf("Found at index %d in %d step(s).\n", pos, steps);
    } else {
        printf("Employee with ID %d not found (%d step(s)).\n", id, steps);
    }
    free(arr);
}

void search_name(Node *root) {
    char key[NAME_LEN];
    read_line("Enter name (or part of name): ", key, NAME_LEN);
    int header = 0;
    int found = search_by_name(root, key, &header);
    if (found == 0) printf("No employee found matching \"%s\".\n", key);
    else            printf("%d record(s) found.\n", found);
}

Node *remove_employee(Node *root) {
    int id = read_int("Enter Employee ID to delete: ");
    int found = 0;
    root = delete_node(root, id, &found);
    printf(found ? "Employee deleted.\n" : "Employee ID %d not found.\n", id);
    return root;
}

void display_all(Node *root) {
    if (!root) { printf("No records to display.\n"); return; }
    print_header();
    inorder(root);
}

void show_stats(Node *root) {
    printf("Total employees : %d\n", count_nodes(root));
    printf("Height of BST   : %d\n", height(root));
}

/* ---------- main ---------- */

int main(void) {
    Node *root = NULL;
    int choice;

    printf("=====================================\n");
    printf("   EMPLOYEE RECORD SEARCHING SYSTEM  \n");
    printf("   (BST + Binary Search)             \n");
    printf("=====================================\n");

    root = load_from_file(root);

    do {
        printf("\n---------------- MENU ----------------\n");
        printf(" 1. Add Employee\n");
        printf(" 2. Search by ID (BST)\n");
        printf(" 3. Search by ID (Binary Search on sorted array)\n");
        printf(" 4. Search by Name\n");
        printf(" 5. Delete Employee\n");
        printf(" 6. Display All (sorted by ID)\n");
        printf(" 7. Show Statistics\n");
        printf(" 8. Save to File\n");
        printf(" 0. Exit\n");
        choice = read_int("Enter your choice: ");

        switch (choice) {
            case 1: root = add_employee(root);    break;
            case 2: search_id_bst(root);          break;
            case 3: search_id_binary(root);       break;
            case 4: search_name(root);            break;
            case 5: root = remove_employee(root); break;
            case 6: display_all(root);            break;
            case 7: show_stats(root);             break;
            case 8: save_to_file(root);           break;
            case 0: save_to_file(root);
                    printf("Exiting... Goodbye!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    free_tree(root);
    return 0;
}
