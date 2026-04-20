#include <stdio.h>   // printf, scanf, fgets, getchar, putchar, sprintf
#include <string.h>  // strlen, strcpy, strcmp
#include <stdlib.h>  // atoi, exit, system
#include <conio.h>   // getch (wait for keypress, Windows only)

int size = 0;         // number of books currently stored
int member_count = 0; // number of members currently stored

struct book {
    int  code_book;       // unique ID of the book
    int  code_member;     // index of member who has it (-1 if none)
    int  price;           // price of the book in Dh
    int  copies;          // number of available copies
    int  days_to_return;  // how many days the member is allowed to keep it
    int  is_issued;       // 1 if currently issued, 0 if not
    char name_book[30];   // title of the book
    char author_name[30]; // name of the author
    char return_date[50]; // due date info shown in list
    char issued_to[30];   // name of the member who has it
} bo[1000];              // array holding up to 1000 books

struct member {
    char member_name[30]; // full name of the member
    char address[30];     // home address
    int  phone;           // phone number
    int  books_taken;     // how many books currently issued (max 1)
    int  total_fine;      // total accumulated fine in Dh
} me[1000];              // array holding up to 1000 members

// ─── input helpers ───────────────────────────────────────────────────────────

void flush_buffer() {
    int c;                                          // temp char variable
    while((c = getchar()) != '\n' && c != EOF);    // discard chars until newline or end
}

void read_str(char *buf, int maxlen) {
    if(fgets(buf, maxlen, stdin) != NULL) {         // read a line from keyboard
        int len = strlen(buf);                       // get its length
        if(len > 0 && buf[len-1] == '\n')           // if last char is newline
            buf[len-1] = '\0';                       // remove it
    }
}

char read_yn() {
    char c;                                                          // stores the answer
    do {
        c = getchar(); flush_buffer();                               // read one char and clear rest
        if(c != 'y' && c != 'Y' && c != 'n' && c != 'N')          // if not valid y/n
            printf("  [!] Please enter y or n : ");                  // ask again
    } while(c != 'y' && c != 'Y' && c != 'n' && c != 'N');        // loop until valid
    return c;                                                        // return the valid answer
}

static int my_isalpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); // true if c is a letter
}

static int my_isdigit(char c) {
    return c >= '0' && c <= '9'; // true if c is a digit
}

void read_alpha_str(char *buf, int maxlen) {
    while(1) {                                                          // keep asking until valid
        read_str(buf, maxlen);                                          // read a line
        int len = strlen(buf);                                          // get its length
        if(len == 0) { printf("  [!] Cannot be empty. Try again : "); continue; } // reject empty
        int has_alpha = 0;                                              // flag: found a letter?
        for(int k = 0; k < len; k++)                                   // check each character
            if(my_isalpha(buf[k])) { has_alpha = 1; break; }          // stop if a letter found
        if(!has_alpha) { printf("  [!] Must contain letters. Try again : "); continue; } // reject digits-only
        break;                                                          // input is valid, exit loop
    }
}

int read_positive_int() {
    char buf[20];                  // temp buffer for the typed number
    while(1) {                     // keep asking until valid
        read_str(buf, sizeof(buf));                                              // read a line
        int len = strlen(buf);                                                   // get its length
        if(len == 0) { printf("  [!] Cannot be empty. Enter a positive number : "); continue; } // reject empty
        int all_digits = 1;                                                      // assume all digits
        for(int k = 0; k < len; k++)                                            // check each char
            if(!my_isdigit(buf[k])) { all_digits = 0; break; }                 // mark if non-digit found
        if(!all_digits) { printf("  [!] Numbers only, no letters. Try again : "); continue; }   // reject letters
        int val = atoi(buf);                                                     // convert string to int
        if(val <= 0) { printf("  [!] Must be greater than 0. Try again : "); continue; }        // reject zero/negative
        return val;                                                              // return valid number
    }
}

// ─── function declarations ───────────────────────────────────────────────────
void intro();         // shows welcome screen
void add_book();      // adds a new book
void add_member();    // adds a new member
void list_book();     // prints all books in a table
void list_member();   // prints all members in a table
void issue_book();    // issues a book to a member
void return_book();   // returns a book and calculates fine
void edit();          // edit menu (modify/delete books or members)
void modify_book();   // edit an existing book's details
void delete_book();   // remove a book from the list
void modify_member(); // edit an existing member's details
void delete_member(); // remove a member from the list

// ─── main ────────────────────────────────────────────────────────────────────
int main() {
    int m;       // stores the menu choice
    do {
        system("cls");                                                              // clear the screen
        printf("\n\n");                                                             // two blank lines
        printf("               ====  B O O K   L I B R A R Y  ====\n\n");         // title above the box
        printf("               +-------------------------------------+\n");         // top border
        printf("               |                                     |\n");         // blank row
        printf("               |   [1]  INTRODUCTION                 |\n");         // option 1
        printf("               |   [2]  ADD NEW BOOK                 |\n");         // option 2
        printf("               |   [3]  ADD NEW MEMBER               |\n");         // option 3
        printf("               |   [4]  ISSUE BOOK                   |\n");         // option 4
        printf("               |   [5]  RETURN BOOK                  |\n");         // option 5
        printf("               |   [6]  LIST OF BOOKS                |\n");         // option 6
        printf("               |   [7]  LIST OF MEMBERS              |\n");         // option 7
        printf("               |   [8]  EDIT                         |\n");         // option 8
        printf("               |   [0]  QUIT                         |\n");         // option 0
        printf("               |                                     |\n");         // blank row
        printf("               +-------------------------------------+\n");         // bottom border
        printf("                 Enter your choice : ");                            // prompt
        scanf("%d", &m);                                                            // read the choice
        flush_buffer();                                                             // clear leftover input

        switch(m) {
            case 1: system("cls"); intro();       break; // show introduction
            case 2: system("cls"); add_book();    break; // go to add book
            case 3: system("cls"); add_member();  break; // go to add member
            case 4: system("cls"); issue_book();  break; // go to issue book
            case 5: system("cls"); return_book(); break; // go to return book
            case 6: system("cls"); list_book();   break; // go to list books
            case 7: system("cls"); list_member(); break; // go to list members
            case 8: system("cls"); edit();        break; // go to edit menu
            case 0: exit(0);                             // quit the program
            default:
                printf("\n  [!] Invalid choice. Press any key...\n"); // unknown choice
                getch();                                               // wait for keypress
                break;
        }
    } while(1); // loop forever until user picks 0
}

// ─── intro ───────────────────────────────────────────────────────────────────
void intro() {
    system("cls");                                                                       // clear screen
    printf("\n");                                                                        // blank line
    printf("  +------------------------------------------------------------+\n");        // top border
    printf("  |               Welcome to Project                           |\n");        // title line 1
    printf("  |                  BOOK  LIBRARY                             |\n");        // title line 2
    printf("  +------------------------------------------------------------+\n");        // separator
    printf("  |                                                            |\n");        // blank row
    printf("  |   This project manages BOOKS and MEMBERS.                  |\n");        // info line 1
    printf("  |   One member can issue one book at a time.                 |\n");        // info line 2
    printf("  |   Late fine : 2 Dh / day.                                  |\n");        // info line 3
    printf("  |                                                            |\n");        // blank row
    printf("  +------------------------------------------------------------+\n");        // bottom border
    printf("\n  Press any key to continue...");                                          // prompt
    getch();                                                                             // wait for keypress
}

// ─── add book ────────────────────────────────────────────────────────────────
void add_book() {
    char f = 'n', m;  // f = add more? m = save?
    int i;            // loop index for duplicate check
    do {
        system("cls");        // clear screen each time
        int flag = 0;         // 0 = code is unique, 1 = duplicate found

        printf("\n");
        printf("  +----------------------------------+\n");  // top border
        printf("  |        ADDITION OF BOOKS         |\n");  // header
        printf("  +----------------------------------+\n\n"); // bottom border + gap

        printf("    Code no      : ");
        bo[size].code_book = read_positive_int(); // read unique book code

        for(i = 0; i < size; i++)                          // loop through existing books
            if(bo[size].code_book == bo[i].code_book)      // if same code found
                flag = 1;                                   // mark as duplicate

        if(!flag) {                                                               // no duplicate
            printf("    Book Name    : "); read_alpha_str(bo[size].name_book,   30); // read book title
            printf("    Author Name  : "); read_alpha_str(bo[size].author_name, 30); // read author
            printf("    Price (Dh)   : "); bo[size].price  = read_positive_int();    // read price
            printf("    Copies       : "); bo[size].copies = read_positive_int();    // read copies

            strcpy(bo[size].return_date, "Not issued"); // default: not issued yet
            strcpy(bo[size].issued_to,   "None");        // default: issued to nobody
            bo[size].code_member    = -1;                // -1 means no member assigned
            bo[size].days_to_return = 0;                 // no days set yet
            bo[size].is_issued      = 0;                 // not issued
            size++;                                      // increase total book count

            printf("\n  +----------------------------------+\n");
            printf("    Save? (y/n)    : "); m = read_yn();               // ask to confirm save
            if(m == 'n' || m == 'N') size--;                              // undo if not saving
            printf("    Add more? (y/n): "); f = read_yn();               // ask to add another
            printf("  +----------------------------------+\n");
        } else {
            printf("\n  [!] Code already exists. Press any key...\n"); // warn duplicate
            getch();                                                    // wait for keypress
            f = 'y';                                                    // loop again
        }
    } while(f == 'y' || f == 'Y'); // repeat if user wants more
}

// ─── add member ──────────────────────────────────────────────────────────────
void add_member() {
    char f = 'n', m; // f = add more? m = save?
    do {
        system("cls"); // clear screen each time

        printf("\n");
        printf("  +----------------------------------+\n");  // top border
        printf("  |          ADD NEW MEMBER          |\n");  // header
        printf("  +----------------------------------+\n\n"); // bottom border + gap

        printf("    Member Name  : "); read_alpha_str(me[member_count].member_name, 30); // read name
        printf("    Address      : "); read_str(me[member_count].address, 30);           // read address
        printf("    Phone        : "); me[member_count].phone = read_positive_int();     // read phone

        me[member_count].books_taken = 0; // starts with no books
        me[member_count].total_fine  = 0; // starts with no fine
        member_count++;                   // increase total member count

        printf("\n  +----------------------------------+\n");
        printf("    Save? (y/n)    : "); m = read_yn();           // ask to confirm save
        if(m == 'n' || m == 'N') member_count--;                  // undo if not saving
        printf("    Add more? (y/n): "); f = read_yn();           // ask to add another
        printf("  +----------------------------------+\n");
    } while(f == 'y' || f == 'Y'); // repeat if user wants more
}

// ─── issue book ──────────────────────────────────────────────────────────────
void issue_book() {
    int code, i, found = 0, member_index = -1, days; // code=book code, found=exists?, days=loan days
    char member_name[30];                             // name typed by user

    system("cls"); // clear screen
    printf("\n");
    printf("  +----------------------------------+\n");  // top border
    printf("  |           ISSUE BOOK             |\n");  // header
    printf("  +----------------------------------+\n\n"); // bottom border + gap

    if(size == 0 || member_count == 0) {                               // nothing to work with
        printf("  [!] No books or members available. Press any key...\n"); // error message
        getch(); return;                                                // exit function
    }

    printf("    Enter Book Code : "); code = read_positive_int(); // read book code to issue

    for(i = 0; i < size; i++)                          // search all books
        if(bo[i].code_book == code) { found = 1; break; } // stop when found

    if(!found)            { printf("\n  [!] Book not found. Press any key...\n");  getch(); return; } // book doesn't exist
    if(bo[i].copies <= 0) { printf("\n  [!] Out of stock. Press any key...\n");    getch(); return; } // no copies left

    do {
        printf("    Member Name   : "); read_alpha_str(member_name, 30); // read member name
        member_index = -1;                                                // reset search result
        for(int j = 0; j < member_count; j++)                            // search all members
            if(strcmp(member_name, me[j].member_name) == 0) { member_index = j; break; } // found
        if(member_index == -1)
            printf("  [!] Member not found. Try again.\n"); // member doesn't exist, retry
    } while(member_index == -1); // keep asking until valid member entered

    if(me[member_index].books_taken >= 1) {                                               // already has a book
        printf("\n  [!] Member already has a book. Return it first. Press any key...\n"); // error
        getch(); return;                                                                   // exit function
    }

    printf("    Days to keep  : "); days = read_positive_int(); // read how many days allowed

    bo[i].copies--;                              // one less copy available
    bo[i].is_issued      = 1;                   // mark book as issued
    bo[i].code_member    = member_index;         // store which member has it
    bo[i].days_to_return = days;                 // store allowed days
    strcpy(bo[i].issued_to, member_name);        // store member name in book record
    sprintf(bo[i].return_date, "Due in %d days", days); // build return date string
    me[member_index].books_taken++;              // member now has one book

    {
        int nlen = strlen(member_name);  // length of the member's name
        int inner = 20 + nlen;           // total inner width: prefix(20) + name length
        int j;
        printf("\n  +");
        for(j = 0; j < inner; j++) putchar('-'); // draw top border dashes
        printf("+\n");
        printf("  | [+] Book issued to %s |\n", member_name); // success message with name
        printf("  +");
        for(j = 0; j < inner; j++) putchar('-'); // draw bottom border dashes
        printf("+\n");
    }
    getch(); // wait for keypress
}

// ─── return book ─────────────────────────────────────────────────────────────
void return_book() {
    int code, i, found = 0, member_index, days_passed, late, fine; // working variables

    system("cls"); // clear screen
    printf("\n");
    printf("  +----------------------------------+\n");  // top border
    printf("  |          RETURN BOOK             |\n");  // header
    printf("  +----------------------------------+\n\n"); // bottom border + gap

    if(size == 0) { printf("  [!] No books. Press any key...\n"); getch(); return; } // nothing to return

    printf("    Enter Book Code : "); code = read_positive_int(); // read code of returned book

    for(i = 0; i < size; i++)                              // search all books
        if(bo[i].code_book == code) { found = 1; break; } // stop when found

    if(!found) {                                                    // book doesn't exist
        printf("\n  [!] Book not found. Press any key...\n");
        getch(); return;                                            // exit function
    }
    if(!bo[i].is_issued) {                                          // book wasn't issued
        printf("\n  [!] This book has not been issued. Press any key...\n");
        getch(); return;                                            // exit function
    }

    member_index = bo[i].code_member;                        // get index of the member who has it
    printf("\n  +----------------------------------+\n");
    printf("  |  Book         : %-16.16s |\n", bo[i].name_book);   // show book name
    printf("  |  Issued To    : %-16.16s |\n", bo[i].issued_to);   // show member name
    printf("  |  Days Allowed : %-16d |\n", bo[i].days_to_return); // show allowed days
    printf("  +----------------------------------+\n\n");

    printf("    Days Passed   : "); days_passed = read_positive_int(); // read actual days used

    late = days_passed - bo[i].days_to_return; // calculate how many days late
    if(late < 0) late = 0;                     // negative means early, treat as 0
    fine = late * 2;                           // 2 Dh per late day
    me[member_index].total_fine += fine;       // add fine to member's total

    bo[i].copies++;                              // one more copy back in stock
    bo[i].is_issued      = 0;                   // book is no longer issued
    bo[i].code_member    = -1;                  // no member assigned
    bo[i].days_to_return = 0;                   // reset days
    strcpy(bo[i].issued_to,   "None");           // reset issued_to field
    strcpy(bo[i].return_date, "Not issued");     // reset return date field
    me[member_index].books_taken--;             // member has one less book

    printf("\n  +----------------------------------+\n");
    printf("  | [+] Book returned successfully.  |\n");  // success message
    if(fine > 0)
        printf("  | [!] Fine: %3d Dh  (late %2d days) |\n", fine, late); // show fine if late
    else
        printf("  | [+] No fine.                     |\n");               // no fine message
    printf("  +----------------------------------+\n");
    getch(); // wait for keypress
}

// ─── list books ──────────────────────────────────────────────────────────────
void list_book() {
    if(size == 0) { printf("\n  [!] No books. Press any key...\n"); getch(); return; } // nothing to show
    system("cls"); // clear screen
    printf("\n");
    printf("  +--------+----------------------+--------------------+-----------+--------+-----------------+--------------------+\n"); // top border
    printf("  | %-6s | %-20s | %-18s | %-9s | %-6s | %-15s | %-18s |\n",
           "CODE", "NAME", "AUTHOR", "PRICE(Dh)", "COPIES", "ISSUED TO", "RETURN DATE"); // column headers
    printf("  +--------+----------------------+--------------------+-----------+--------+-----------------+--------------------+\n"); // header separator
    for(int i = 0; i < size; i++)                                                        // loop through every book
        printf("  | %-6d | %-20.20s | %-18.18s | %-9d | %-6d | %-15.15s | %-18.18s |\n",
               bo[i].code_book, bo[i].name_book, bo[i].author_name,
               bo[i].price, bo[i].copies, bo[i].issued_to, bo[i].return_date); // print one row per book
    printf("  +--------+----------------------+--------------------+-----------+--------+-----------------+--------------------+\n"); // bottom border
    printf("  Total books : %d\n\n", size);          // show total count
    printf("  Press any key to continue...");
    getch(); // wait for keypress
}

// ─── list members ────────────────────────────────────────────────────────────
void list_member() {
    if(member_count == 0) { printf("\n  [!] No members. Press any key...\n"); getch(); return; } // nothing to show
    system("cls"); // clear screen
    printf("\n");
    printf("  +----------------------+-----------------+--------------+-------------+------------+\n"); // top border
    printf("  | %-20s | %-15s | %-12s | %-11s | %-10s |\n",
           "NAME", "ADDRESS", "PHONE", "BOOKS TAKEN", "TOTAL FINE"); // column headers
    printf("  +----------------------+-----------------+--------------+-------------+------------+\n"); // header separator
    for(int i = 0; i < member_count; i++) {                          // loop through every member
        char fine_str[15];
        sprintf(fine_str, "%d Dh", me[i].total_fine);               // format fine as "X Dh"
        printf("  | %-20.20s | %-15.15s | %-12d | %-11d | %-10s |\n",
               me[i].member_name, me[i].address,
               me[i].phone, me[i].books_taken, fine_str);           // print one row per member
    }
    printf("  +----------------------+-----------------+--------------+-------------+------------+\n"); // bottom border
    printf("  Total members : %d\n\n", member_count); // show total count
    printf("  Press any key to continue...");
    getch(); // wait for keypress
}

// ─── edit menu ───────────────────────────────────────────────────────────────
void edit() {
    int v, c; // v = main edit choice, c = sub-menu choice
    do {
        system("cls"); // clear screen
        printf("\n\n");
        printf("               +----------------------------+\n");  // top border
        printf("               |         EDIT MENU          |\n");  // header
        printf("               +----------------------------+\n");  // separator
        printf("               |                            |\n");  // blank row
        printf("               |   [1]  BOOKS               |\n");  // option 1
        printf("               |   [2]  MEMBERS             |\n");  // option 2
        printf("               |   [0]  EXIT                |\n");  // option 0
        printf("               |                            |\n");  // blank row
        printf("               +----------------------------+\n");  // bottom border
        printf("                 Choice : ");

        if(scanf("%d", &v) != 1) { flush_buffer(); continue; } // skip bad input
        flush_buffer();                                         // clear leftover input

        if(v == 0) return; // exit edit menu

        if(v != 1 && v != 2) {                                              // invalid choice
            printf("\n  [!] Please enter 0, 1 or 2. Press any key...\n");   // error message
            getch(); continue;                                               // loop again
        }

        system("cls"); // clear for sub-menu
        printf("\n\n");
        if(v == 1) {
            printf("               +----------------------------+\n"); // top border
            printf("               |         EDIT BOOKS         |\n"); // books sub-header
        } else {
            printf("               +----------------------------+\n"); // top border
            printf("               |        EDIT MEMBERS        |\n"); // members sub-header
        }
        printf("               +----------------------------+\n"); // separator
        printf("               |                            |\n"); // blank row
        printf("               |   [1]  MODIFY              |\n"); // option 1
        printf("               |   [2]  DELETE              |\n"); // option 2
        printf("               |   [0]  EXIT                |\n"); // option 0
        printf("               |                            |\n"); // blank row
        printf("               +----------------------------+\n"); // bottom border
        printf("                 Choice : ");

        if(scanf("%d", &c) != 1) { flush_buffer(); continue; } // skip bad input
        flush_buffer();                                         // clear leftover input

        if(c == 0) { continue; } // back to edit main menu

        if(c != 1 && c != 2) {                                              // invalid choice
            printf("\n  [!] Please enter 0, 1 or 2. Press any key...\n");   // error message
            getch(); continue;                                               // loop again
        }

        if(v == 1) {
            if(c == 1) modify_book(); // go to modify book
            else       delete_book(); // go to delete book
        } else {
            if(c == 1) modify_member(); // go to modify member
            else       delete_member(); // go to delete member
        }

    } while(1); // loop until user exits
}

// ─── modify book ─────────────────────────────────────────────────────────────
void modify_book() {
    int e, i;  // e = code to search, i = index found
    char n;    // n = modify more?
    do {
        system("cls"); // clear screen
        int flag = 0;  // 0 = not found yet

        printf("\n");
        printf("  +----------------------------------+\n");  // top border
        printf("  |          MODIFY BOOK             |\n");  // header
        printf("  +----------------------------------+\n\n"); // bottom border + gap

        printf("    Book code    : "); e = read_positive_int(); // read code of book to modify
        for(i = 0; i < size; i++)                               // search all books
            if(bo[i].code_book == e) { flag = 1; break; }      // stop when found

        if(flag) {
            printf("    New Name     : "); read_alpha_str(bo[i].name_book,   30); // update title
            printf("    New Author   : "); read_alpha_str(bo[i].author_name, 30); // update author
            printf("    New Price    : "); bo[i].price  = read_positive_int();    // update price
            printf("    New Copies   : "); bo[i].copies = read_positive_int();    // update copies
            printf("\n  +----------------------------------+\n");
            printf("  | [+] Book modified successfully.  |\n"); // success message
            printf("  +----------------------------------+\n");
            getch(); // wait for keypress
        } else {
            printf("\n  [!] Book not found. Press any key...\n"); getch(); // book doesn't exist
        }
        printf("\n  Modify more? (y/n): "); n = read_yn(); // ask to modify another
    } while(n == 'y' || n == 'Y'); // repeat if yes
}

// ─── delete book ─────────────────────────────────────────────────────────────
void delete_book() {
    int e, i, j; // e = code to search, i = index found, j = shift index
    char n;      // n = delete more?
    do {
        system("cls"); // clear screen
        int flag = 0;  // 0 = not found yet

        printf("\n");
        printf("  +----------------------------------+\n");  // top border
        printf("  |          DELETE BOOK             |\n");  // header
        printf("  +----------------------------------+\n\n"); // bottom border + gap

        printf("    Book code    : "); e = read_positive_int(); // read code of book to delete
        for(i = 0; i < size; i++)                               // search all books
            if(bo[i].code_book == e) { flag = 1; break; }      // stop when found

        if(flag) {
            for(j = i; j < size - 1; j++) bo[j] = bo[j+1]; // shift all books left to fill gap
            size--;                                           // decrease total count
            printf("\n  +----------------------------------+\n");
            printf("  | [+] Book deleted successfully.   |\n"); // success message
            printf("  +----------------------------------+\n");
            getch(); // wait for keypress
        } else {
            printf("\n  [!] Book not found. Press any key...\n"); getch(); // book doesn't exist
        }
        printf("\n  Delete more? (y/n): "); n = read_yn(); // ask to delete another
    } while(n == 'y' || n == 'Y'); // repeat if yes
}

// ─── modify member ───────────────────────────────────────────────────────────
void modify_member() {
    int i;          // index of found member
    char name[30];  // name typed to search
    char n;         // n = modify more?
    do {
        system("cls"); // clear screen
        int flag = 0;  // 0 = not found yet

        printf("\n");
        printf("  +----------------------------------+\n");  // top border
        printf("  |         MODIFY MEMBER            |\n");  // header
        printf("  +----------------------------------+\n\n"); // bottom border + gap

        printf("    Member name  : "); read_alpha_str(name, 30);              // read name to search
        for(i = 0; i < member_count; i++)                                     // search all members
            if(strcmp(me[i].member_name, name) == 0) { flag = 1; break; }    // stop when found

        if(flag) {
            printf("    New Name     : "); read_alpha_str(me[i].member_name, 30); // update name
            printf("    New Address  : "); read_str(me[i].address, 30);           // update address
            printf("    New Phone    : "); me[i].phone = read_positive_int();     // update phone
            printf("\n  +----------------------------------+\n");
            printf("  | [+] Member modified successfully.|\n"); // success message
            printf("  +----------------------------------+\n");
            getch(); // wait for keypress
        } else {
            printf("\n  [!] Member not found. Press any key...\n"); getch(); // member doesn't exist
        }
        printf("\n  Modify more? (y/n): "); n = read_yn(); // ask to modify another
    } while(n == 'y' || n == 'Y'); // repeat if yes
}

// ─── delete member ───────────────────────────────────────────────────────────
void delete_member() {
    int i, j;       // i = index found, j = shift index
    char name[30];  // name typed to search
    char n;         // n = delete more?
    do {
        system("cls"); // clear screen
        int flag = 0;  // 0 = not found yet

        printf("\n");
        printf("  +----------------------------------+\n");  // top border
        printf("  |         DELETE MEMBER            |\n");  // header
        printf("  +----------------------------------+\n\n"); // bottom border + gap

        printf("    Member name  : "); read_alpha_str(name, 30);              // read name to search
        for(i = 0; i < member_count; i++)                                     // search all members
            if(strcmp(me[i].member_name, name) == 0) { flag = 1; break; }    // stop when found

        if(flag) {
            for(j = i; j < member_count - 1; j++) me[j] = me[j+1]; // shift members left to fill gap
            member_count--;                                           // decrease total count
            printf("\n  +----------------------------------+\n");
            printf("  | [+] Member deleted successfully. |\n"); // success message
            printf("  +----------------------------------+\n");
            getch(); // wait for keypress
        } else {
            printf("\n  [!] Member not found. Press any key...\n"); getch(); // member doesn't exist
        }
        printf("\n  Delete more? (y/n): "); n = read_yn(); // ask to delete another
    } while(n == 'y' || n == 'Y'); // repeat if yes
}
