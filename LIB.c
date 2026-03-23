#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


// Setting boundries for book title, register number, borrow limit, capacity of catalogue
#define MAX_STRING 100
#define REGNO_LENGTH 15
#define MAX_BORROW 3
#define INITIAL_CAPACITY 10

// Defining the structures for storing and writing data into files
typedef struct {
    int id;
    char title[MAX_STRING];
    char author[MAX_STRING];
    int isAvailable;            // 1 = Available, 0 = Issued
    char borrowNum[REGNO_LENGTH]; 
} Book;

typedef struct {
    char regNum[REGNO_LENGTH];
    int borrowedCount;          
} Student;

// Allocating memory for student and book before lauching menu
Book *bookList = NULL;
int currentBookCount = 0;
int maxBookCapacity = INITIAL_CAPACITY;
int nextBookId = 1;

Student *studentList = NULL;
int currentStudentCount = 0;
int maxStudentCapacity = INITIAL_CAPACITY;

// Helper Prototypes
void safeInput(char *buffer, int size);
void removePipes(char *str);
void toUpperCase(char *str);
int validateRegNo(char *regNo);
int getValidInt();
void ensureBookCapacity();
void ensureStudentCapacity();

// Core Function Prototypes
void loadData();
void saveData();
void addBook();
void issueBook();
void returnBook();
void searchBook();
void deleteBook();
void listBooks();
void addStudent();
void displayStudents();
void deleteStudent();
void updateLimits();

// Main Function 
int main() {
    int choice;
    
    // Allocating memory in computer for book and student data
    bookList = (Book *)malloc(maxBookCapacity * sizeof(Book));
    studentList = (Student *)malloc(maxStudentCapacity * sizeof(Student));
    
    // Loading book and student text files from local
    loadData();

    // starting infinite loop till user wants to use menu
    while (1) {
        
        // choices 
        printf("      LIBRARY BOOK TRACKING SYSTEM      \n");
        printf("1. Add Book\n");
        printf("2. Issue Book\n");
        printf("3. Return Book\n");
        printf("4. Search Book\n");
        printf("5. Delete Book\n");
        printf("6. List Books\n");
        printf("7. Register New Student\n");     
        printf("8. Display Registered Students\n");
        printf("9. Delete Student\n");
        printf("10. Update Memory Limits\n");
        printf("11. Exit\n");
        printf("Enter your choice: ");
        
        choice = getValidInt();

        // mapping choice to corresponding function
        switch (choice) {
            case 1: addBook(); break;
            case 2: issueBook(); break;
            case 3: returnBook(); break;
            case 4: searchBook(); break;
            case 5: deleteBook(); break;
            case 6: listBooks(); break;
            case 7: addStudent(); break;         
            case 8: displayStudents(); break;
            case 9: deleteStudent(); break;
            case 10: updateLimits(); break;
            case 11: 
                saveData();
                free(bookList);
                free(studentList);
                printf("Data saved successfully. Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice! Please enter a number between 1 and 11.\n");
        }
    }
    return 0;
}

//Helper Functions Implementation 


// Removing trailing newline from user input to prevent storage errors
void safeInput(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }
    }
}

// When retriving data from text files
// Used to remove delimiter(|) used in text files to access specific data field of record
void removePipes(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '|') {
            str[i] = ' ';
        }
    }
}


//Converting input to upper case for input related tasks in menu
// Improves QOL for user
void toUpperCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

// Validates format of register number
int validateRegNo(char *regNo) {
    if (strlen(regNo) != 9) return 0;
    for (int i = 0; i < 9; i++) {
        if (i < 2 || i > 4) {
            if (!isdigit(regNo[i])) return 0;
        } else {
            if (!isalpha(regNo[i])) return 0;
        }
    }
    return 1;
}


// Vallidate the input is a number depending on context of operation in mneu (ie. choice selection)
int getValidInt() {
    int val;
    while (scanf("%d", &val) != 1) {
        printf("Invalid input. Please enter a number: ");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF); 
    }
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF); 
    return val;
}

// manages and expands capacity for storing book records
void ensureBookCapacity() {
    if (currentBookCount >= maxBookCapacity) {
        maxBookCapacity *= 2;
        bookList = (Book *)realloc(bookList, maxBookCapacity * sizeof(Book));
    }
}

// manages and expands capacity for storing student records
void ensureStudentCapacity() {
    if (currentStudentCount >= maxStudentCapacity) {
        maxStudentCapacity *= 2;
        studentList = (Student *)realloc(studentList, maxStudentCapacity * sizeof(Student));
    }
}

//File Handling Implementation


void loadData() {
    FILE *bf = fopen("books.txt", "r");
    if (bf) {
        char line[256];
        while (fgets(line, sizeof(line), bf)) {
            ensureBookCapacity();
            //using scanning sets
            sscanf(line, "%d|%[^|]|%[^|]|%d|%[^\n\r]", 
                   &bookList[currentBookCount].id, 
                   bookList[currentBookCount].title, 
                   bookList[currentBookCount].author, 
                   &bookList[currentBookCount].isAvailable, 
                   bookList[currentBookCount].borrowNum);
                   
            toUpperCase(bookList[currentBookCount].title);
            toUpperCase(bookList[currentBookCount].author);
            toUpperCase(bookList[currentBookCount].borrowNum);
            
            //Ensure nextBookId is always higher than any loaded ID
            if (bookList[currentBookCount].id >= nextBookId) {
                nextBookId = bookList[currentBookCount].id + 1;
            }
            
            currentBookCount++;
        }
        fclose(bf);
    } else {
        printf("[INFO] books.txt not found. A new file will be created upon saving.\n");
    }

    FILE *sf = fopen("students.txt", "r");
    if (sf) {
        char line[256];
        while (fgets(line, sizeof(line), sf)) {
            ensureStudentCapacity();
            sscanf(line, "%[^|]|%d", 
                   studentList[currentStudentCount].regNum, 
                   &studentList[currentStudentCount].borrowedCount);
                   
            //clean and concise data upon load
            toUpperCase(studentList[currentStudentCount].regNum);
            
            currentStudentCount++;
        }
        fclose(sf);
    } else {
        printf("[INFO] students.txt not found. A new file will be created upon saving.\n");
    }
    printf("Data loaded. Books: %d, Students: %d\n", currentBookCount, currentStudentCount);
}


// function for saving data and informing user, incase a connection error occurs preventing data transfer
void saveData() {
    FILE *bf = fopen("books.txt", "w");
    if (bf == NULL) {
        printf("\n[CRITICAL ERROR] Could not save books.txt! Check folder permissions or antivirus.\n");
    } else {
        for (int i = 0; i < currentBookCount; i++) {
            fprintf(bf, "%d|%s|%s|%d|%s\n", 
                    bookList[i].id, bookList[i].title, bookList[i].author, 
                    bookList[i].isAvailable, bookList[i].borrowNum);
        }
        fclose(bf);
    }

    FILE *sf = fopen("students.txt", "w");
    if (sf == NULL) {
        printf("\n[CRITICAL ERROR] Could not save students.txt! Check folder permissions or antivirus.\n");
    } else {
        for (int i = 0; i < currentStudentCount; i++) {
            fprintf(sf, "%s|%d\n", studentList[i].regNum, studentList[i].borrowedCount);
        }
        fclose(sf);
    }
}

//Feature Implementations



// Adding valid book info into book file.
void addBook() {
    char title[MAX_STRING], author[MAX_STRING];
    
    printf("\nEnter Book Title: ");
    safeInput(title, MAX_STRING);
    removePipes(title);
    toUpperCase(title); // Universal Case Enforcement

    for (int i = 0; i < currentBookCount; i++) {
        if (strcmp(bookList[i].title, title) == 0) {
            printf("Error: A book with this title already exists!\n");
            return;
        }
    }

    printf("Enter Book Author: ");
    safeInput(author, MAX_STRING);
    removePipes(author);
    toUpperCase(author); // Universal Case Enforcement

    ensureBookCapacity();

    int newId = nextBookId++;

    bookList[currentBookCount].id = newId;
    strcpy(bookList[currentBookCount].title, title);
    strcpy(bookList[currentBookCount].author, author);
    bookList[currentBookCount].isAvailable = 1;
    strcpy(bookList[currentBookCount].borrowNum, "NONE");

    currentBookCount++;
    saveData();
    printf("Book '%s' added successfully with ID: %d\n", title, newId);
}


//issuing available book to valid register numbers
void issueBook() {
    int bId, bIndex = -1, sIndex = -1;
    char regNo[REGNO_LENGTH];

    printf("\nEnter Book ID to issue: ");
    bId = getValidInt();

    for (int i = 0; i < currentBookCount; i++) {
        if (bookList[i].id == bId) {
            bIndex = i;
            break;
        }
    }

    if (bIndex == -1) {
        printf("Error: Book ID %d not found.\n", bId);
        return;
    }
    if (bookList[bIndex].isAvailable == 0) {
        printf("Error: Book is currently issued to %s.\n", bookList[bIndex].borrowNum);
        return;
    }

    printf("Enter Student Registration Number (DDCCCDDDD): ");
    safeInput(regNo, REGNO_LENGTH);
    toUpperCase(regNo);

    if (!validateRegNo(regNo)) {
        printf("Error: Invalid Registration Number format.\n");
        return;
    }

    for (int i = 0; i < currentStudentCount; i++) {
        if (strcmp(studentList[i].regNum, regNo) == 0) {
            sIndex = i;
            break;
        }
    }

    if (sIndex == -1) {
        printf("Error: Student is not registered. Please register the student first (Option 7).\n");
        return;
    }

    if (studentList[sIndex].borrowedCount >= MAX_BORROW) {
        printf("Error: Student has already reached the maximum borrow limit (%d).\n", MAX_BORROW);
        return;
    }

    bookList[bIndex].isAvailable = 0;
    strcpy(bookList[bIndex].borrowNum, regNo);
    studentList[sIndex].borrowedCount++;

    saveData();
    printf("Book issued successfully to %s.\n", regNo);
}


// returning book back to book file from student
void returnBook() {
    int bId, bIndex = -1;
    printf("\nEnter Book ID to return: ");
    bId = getValidInt();

    for (int i = 0; i < currentBookCount; i++) {
        if (bookList[i].id == bId) {
            bIndex = i;
            break;
        }
    }

    if (bIndex == -1 || bookList[bIndex].isAvailable == 1) {
        printf("Error: Book ID not found or is already marked as available.\n");
        return;
    }

    char regNo[REGNO_LENGTH];
    strcpy(regNo, bookList[bIndex].borrowNum);

    for (int i = 0; i < currentStudentCount; i++) {
        if (strcmp(studentList[i].regNum, regNo) == 0) {
            studentList[i].borrowedCount--;
            break;
        }
    }

    bookList[bIndex].isAvailable = 1;
    strcpy(bookList[bIndex].borrowNum, "NONE");

    saveData();
    printf("Book returned successfully.\n");
}


//dual search of book based on ID or keyword(case insensitive for better results)
void searchBook() {
    int searchType;
    printf("\n--- Search Book ---\n");
    printf("1. Search by Book ID\n");
    printf("2. Search by Title Keyword\n");
    printf("Enter choice: ");
    searchType = getValidInt();

    int found = 0;

    if (searchType == 1) {
        printf("Enter Book ID: ");
        int searchId = getValidInt();
        for (int i = 0; i < currentBookCount; i++) {
            if (bookList[i].id == searchId) {
                printf("ID: %d | Title: %s | Author: %s | Status: %s\n", 
                       bookList[i].id, bookList[i].title, bookList[i].author, 
                       bookList[i].isAvailable ? "Available" : "Issued");
                found = 1;
                break; 
            }
        }
    } else if (searchType == 2) {
        char keyword[MAX_STRING];
        
        printf("Enter Title Keyword: ");
        safeInput(keyword, MAX_STRING);
        toUpperCase(keyword); // Convert search term to uppercase
        
        for (int i = 0; i < currentBookCount; i++) {
            // Because our saved titles are guaranteed uppercase, simple strstr works perfectly
            if (strstr(bookList[i].title, keyword) != NULL) {
                printf("ID: %d | Title: %s | Author: %s | Status: %s\n", 
                       bookList[i].id, bookList[i].title, bookList[i].author, 
                       bookList[i].isAvailable ? "Available" : "Issued");
                found = 1;
            }
        }
    } else {
        printf("Invalid search choice.\n");
        return;
    }

    if (!found) printf("No matching books found.\n");
}


// deletes book from book file, as long it is NOT borrowed currently
void deleteBook() {
    int bId, bIndex = -1;
    printf("\nEnter Book ID to delete: ");
    bId = getValidInt();

    for (int i = 0; i < currentBookCount; i++) {
        if (bookList[i].id == bId) {
            bIndex = i;
            break;
        }
    }

    if (bIndex == -1) {
        printf("Error: Book ID not found.\n");
        return;
    }
    if (bookList[bIndex].isAvailable == 0) {
        printf("Error: Cannot delete an issued book. It must be returned first.\n");
        return;
    }

    for (int i = bIndex; i < currentBookCount - 1; i++) {
        bookList[i] = bookList[i + 1];
    }
    currentBookCount--;
    saveData();
    printf("Book deleted successfully.\n");
}

// list current set of book and info from book file
void listBooks() {
    printf("\n--- AVAILABLE BOOKS ---\n");
    int availCount = 0;
    for (int i = 0; i < currentBookCount; i++) {
        if (bookList[i].isAvailable == 1) {
            printf("[%d] %s by %s\n", bookList[i].id, bookList[i].title, bookList[i].author);
            availCount++;
        }
    }
    if (availCount == 0) printf("No available books.\n");
    
    printf("\n--- BORROWED BOOKS ---\n");
    int borrowedCount = 0;
    for (int i = 0; i < currentBookCount; i++) {
        if (bookList[i].isAvailable == 0) {
            printf("[%d] %s by %s (Issued to: %s)\n", 
                   bookList[i].id, bookList[i].title, bookList[i].author, bookList[i].borrowNum);
            borrowedCount++;
        }
    }
    if (borrowedCount == 0) printf("No borrowed books.\n");
}


//add student register number to student file (case in-sensitive)
void addStudent() {
    char regNo[REGNO_LENGTH];

    printf("\nEnter Student Registration Number to add (DDCCCDDDD): ");
    safeInput(regNo, REGNO_LENGTH);
    toUpperCase(regNo); 

    if (!validateRegNo(regNo)) {
        printf("Error: Invalid Registration Number format. Must be like 23BCE1234.\n");
        return;
    }

    for (int i = 0; i < currentStudentCount; i++) {
        if (strcmp(studentList[i].regNum, regNo) == 0) {
            printf("Error: This Registration Number is already registered!\n");
            return;
        }
    }

    ensureStudentCapacity();

    strcpy(studentList[currentStudentCount].regNum, regNo);
    studentList[currentStudentCount].borrowedCount = 0;
    currentStudentCount++;

    saveData();
    printf("Student %s registered successfully.\n", regNo);
}

//display student from student file along with books borrowed actively
void displayStudents() {
    printf("\n--- REGISTERED STUDENTS ---\n");
    if (currentStudentCount == 0) {
        printf("No students registered yet.\n");
        return;
    }
    for (int i = 0; i < currentStudentCount; i++) {
        printf("RegNo: %s | Books Borrowed: %d\n", studentList[i].regNum, studentList[i].borrowedCount);
    }
}

// delete student from student file
// Returns all books of deleted student AUTOMATICALLY 
void deleteStudent() {
    char regNo[REGNO_LENGTH];
    int sIndex = -1;

    printf("\nEnter Student Registration Number to delete: ");
    safeInput(regNo, REGNO_LENGTH);
    toUpperCase(regNo); 

    for (int i = 0; i < currentStudentCount; i++) {
        if (strcmp(studentList[i].regNum, regNo) == 0) {
            sIndex = i;
            break;
        }
    }

    if (sIndex == -1) {
        printf("Error: Student not found.\n");
        return;
    }

    int returnedCount = 0;
    for (int i = 0; i < currentBookCount; i++) {
        if (strcmp(bookList[i].borrowNum, regNo) == 0) {
            bookList[i].isAvailable = 1;
            strcpy(bookList[i].borrowNum, "NONE");
            returnedCount++;
        }
    }

    for (int i = sIndex; i < currentStudentCount - 1; i++) {
        studentList[i] = studentList[i + 1];
    }
    currentStudentCount--;
    
    saveData();
    printf("Student deleted. %d books automatically returned to the library.\n", returnedCount);
}

// Update memory limits of student and books files on the go
void updateLimits() {
    printf("\n--- Update Memory Limits ---\n");
    printf("Current Book Capacity: %d\n", maxBookCapacity);
    printf("Enter new Book Capacity: ");
    int newBookCap = getValidInt();

    if (newBookCap > maxBookCapacity) {
        maxBookCapacity = newBookCap;
        bookList = (Book *)realloc(bookList, maxBookCapacity * sizeof(Book));
        printf("Book capacity increased to %d.\n", maxBookCapacity);
    } else {
        printf("Error: New limit must be greater than current limit to prevent data loss.\n");
    }

    printf("\nCurrent Student Capacity: %d\n", maxStudentCapacity);
    printf("Enter new Student Capacity: ");
    int newStudCap = getValidInt();

    if (newStudCap > maxStudentCapacity) {
        maxStudentCapacity = newStudCap;
        studentList = (Student *)realloc(studentList, maxStudentCapacity * sizeof(Student));
        printf("Student capacity increased to %d.\n", maxStudentCapacity);
    } else {
        printf("Error: New limit must be greater than current limit to prevent data loss.\n");
    }
}