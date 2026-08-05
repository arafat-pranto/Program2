#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>
#include <windows.h>


struct Booking {
    int roomNum;
    char roomType[20];
    char ac[10];
    char tv[10];
    char food[10];
    int price;
    char guestName[50];
};

struct Complaint {
    int roomNo;
    char guestName[50];
    char issue[100];
};


void welcomeScreen();
void loginChoice();
void loginScreen(int type);
void mainMenu();
void newBooking();
void editBooking();
void deleteBooking();
void report();
void searchRoomStatus();
void restaurantBill();


int main() {
    SetConsoleTitle("VNX HOTEL Management System");
    welcomeScreen();
    loginChoice();
    return 0;
}


void welcomeScreen() {
    int i;
    system("cls");

    // Set console color: 0 = Black background, B = Bright Aqua text
    system("color 0B");

    // VNX ASCII Art
    printf("\n\n\n\t\t   __      __  __    _  __   __ ");
    printf("\n\t\t   \\ \\    / / |  \\  | | \\ \\ / / ");
    printf("\n\t\t    \\ \\  / /  | |\\\\ | |  \\   /  ");
    printf("\n\t\t     \\ \\/ /   | | \\\\| |  / _ \\  ");
    printf("\n\t\t      \\__/    |_|  \\__| /_/ \\_\\ ");

    // HOTEL ASCII Art
    printf("\n\n\t\t  _    _   ____   _______  ______  _      ");
    printf("\n\t\t | |  | | / __ \\ |__   __||  ____|| |     ");
    printf("\n\t\t | |__| || |  | |   | |   | |__   | |     ");
    printf("\n\t\t |  __  || |  | |   | |   |  __|  | |     ");
    printf("\n\t\t | |  | || |__| |   | |   | |____ | |____ ");
    printf("\n\t\t |_|  |_| \\____/    |_|   |______||______|");

    printf("\n\n\n\t\t       Initializing System...");
    printf("\n\t\t       ");


    for(i = 0; i < 35; i++) {
        printf("%c", 219);
        Sleep(40);
    }

    printf("\n\n\t\t       System Ready!");
    Sleep(1000);


    system("color 0F");
}


void loginChoice() {
    int choice;
    system("cls");
    printf("\n\n\n\t\t1. Admin Login\n\t\t2. User Login\n\t\t3. Exit\n\n\t\tChoice: ");
    scanf("%d", &choice);
    if(choice == 1 || choice == 2) loginScreen(choice);
    else if(choice == 3) exit(0);
    else loginChoice();
}


void loginScreen(int type) {
    char username[30], password[20], ch;
    int i = 0;
    system("cls");

    printf("\n\n\n\t\t--- %s Login ---", (type == 1) ? "Admin" : "User");
    printf("\n\t\tUsername: ");
    scanf("%s", username);


    while ((getchar()) != '\n');

    printf("\t\tPassword: ");
    while (1) {
        ch = getch();
        if (ch == 13) {
            password[i] = '\0';
            break;
        }
        else if (ch == 8 && i > 0) {
            i--;
            printf("\b \b");
        }
        else if (i < 19) {
            password[i++] = ch;
            printf("*");
        }
    }


    if (type == 1) {
        if(strcmp(username, "vnxhotel") == 0 && strcmp(password, "1234") == 0) {
            printf("\n\tAdmin Login Successful!");
            Sleep(800);
            mainMenu();
        } else {
            printf("\n\tInvalid Admin Credentials!");
            Sleep(800);
            loginChoice();
        }
    }
    else if (type == 2) {
        if(strcmp(username, "user") == 0 && strcmp(password, "1234") == 0) {
            printf("\n\tUser Login Successful!");
            Sleep(800);
            mainMenu();
        } else {
            printf("\n\tInvalid User Credentials!");
            Sleep(800);
            loginChoice();
        }
    }
}


void mainMenu() {
    int choice;
    system("cls");
    printf("\n\n\t\tMain Menu\n\t\t");
    for(int j=0; j<60; j++) printf("%c", 205);
    printf("\n\n\t\t1 : New Booking\n\t\t2 : Edit New Thing\n\t\t3 : Delete Booking (Cancel)\n\t\t4 : Report (Issues)\n\t\t5 : Search Room Status\n\t\t6 : Restaurant\n\t\t7 : Exit");
    printf("\n\n\t\tEnter choice: ");
    scanf("%d", &choice);
    switch(choice) {
        case 1: newBooking(); break;
        case 2: editBooking(); break;
        case 3: deleteBooking(); break;
        case 4: report(); break;
        case 5: searchRoomStatus(); break;
        case 6: restaurantBill(); break;
        case 7: exit(0); break;
        default: mainMenu();
    }
}


void newBooking() {
    struct Booking b;
    FILE *fp;
    system("cls");
    printf("\n\n\t--- New Booking System ---");
    printf("\n\tGuest Name: "); scanf("%s", b.guestName);
    printf("\t1. Room Number: "); scanf("%d", &b.roomNum);
    printf("\t2. Room Type: "); scanf("%s", b.roomType);
    printf("\t3. A/C (Yes/No): "); scanf("%s", b.ac);
    printf("\t4. TV (Yes/No): "); scanf("%s", b.tv);
    printf("\t5. Food (Yes/No): "); scanf("%s", b.food);
    printf("\t6. Room Price: "); scanf("%d", &b.price);

    fp = fopen("bookings.dat", "ab");
    fwrite(&b, sizeof(struct Booking), 1, fp);
    fclose(fp);
    printf("\n\tBooking Saved Successfully!");
    getch(); mainMenu();
}


void editBooking() {
    int rNum, found = 0;
    struct Booking b;
    FILE *fp, *ft;
    system("cls");
    printf("\n\tEnter Room No to Edit: ");
    scanf("%d", &rNum);
    fp = fopen("bookings.dat", "rb");
    ft = fopen("temp.dat", "wb");
    if(fp != NULL) {
        while(fread(&b, sizeof(struct Booking), 1, fp)) {
            if(b.roomNum == rNum) {
                found = 1;
                printf("\n\tNew Guest Name: "); scanf("%s", b.guestName);
                printf("\tNew Room Type: "); scanf("%s", b.roomType);
                printf("\tNew A/C: "); scanf("%s", b.ac);
                printf("\tNew TV: "); scanf("%s", b.tv);
                printf("\tNew Food: "); scanf("%s", b.food);
                printf("\tNew Price: "); scanf("%d", &b.price);
            }
            fwrite(&b, sizeof(struct Booking), 1, ft);
        }
        fclose(fp); fclose(ft);
        remove("bookings.dat");
        rename("temp.dat", "bookings.dat");
    }
    if(found) printf("\n\tUpdated!"); else printf("\n\tNot Found!");
    getch(); mainMenu();
}


void deleteBooking() {
    int rNum, found = 0;
    struct Booking b;
    FILE *fp, *ft;
    system("cls");
    printf("\n\tEnter Room Number to Cancel: ");
    scanf("%d", &rNum);
    fp = fopen("bookings.dat", "rb");
    ft = fopen("temp_del.dat", "wb");
    if(fp != NULL) {
        while(fread(&b, sizeof(struct Booking), 1, fp)) {
            if(b.roomNum == rNum) found = 1;
            else fwrite(&b, sizeof(struct Booking), 1, ft);
        }
        fclose(fp); fclose(ft);
        remove("bookings.dat");
        rename("temp_del.dat", "bookings.dat");
    }
    if(found) printf("\n\tCancelled!"); else printf("\n\tNot Found!");
    getch(); mainMenu();
}


void report() {
    struct Complaint c;
    int choice;
    FILE *fp;
    system("cls");
    printf("\n\n\t--- Issue Report ---");
    printf("\n\tRoom No: "); scanf("%d", &c.roomNo);
    printf("\tGuest Name: "); scanf("%s", c.guestName);
    printf("\n\t1. Room Cleaning 2. Washroom 3. Food 4. Room 5. Staff\n\t6. Missing 7. Gym 8. Miss Behaviour 9. Others");
    printf("\n\tChoice: "); scanf("%d", &choice);

    switch(choice) {
        case 1: strcpy(c.issue, "Room Cleaning"); break;
        case 2: strcpy(c.issue, "Washroom Issues"); break;
        case 3: strcpy(c.issue, "Food Problem"); break;
        case 4: strcpy(c.issue, "Room Problem"); break;
        case 5: strcpy(c.issue, "Staff Behaviour"); break;
        case 6: strcpy(c.issue, "Missing Item"); break;
        case 7: strcpy(c.issue, "Gym Problem"); break;
        case 8: strcpy(c.issue, "Miss Behaviour"); break;
        default: printf("\tDescribe: "); scanf("%s", c.issue);
    }
    fp = fopen("complaints.txt", "a");
    fprintf(fp, "Room: %d | Guest: %s | Issue: %s\n", c.roomNo, c.guestName, c.issue);
    fclose(fp);
    printf("\n\tReported!"); getch(); mainMenu();
}


void searchRoomStatus() {
    int rNum, found = 0;
    struct Booking b;
    FILE *fp = fopen("bookings.dat", "rb");
    system("cls");
    printf("\n\tEnter Room No: "); scanf("%d", &rNum);
    if(fp != NULL) {
        while(fread(&b, sizeof(struct Booking), 1, fp)) {
            if(b.roomNum == rNum) {
                found = 1;
                printf("\n\tSTATUS: BOOKED\n\tGuest: %s", b.guestName);
                break;
            }
        }
        fclose(fp);
    }
    if(!found) printf("\n\tSTATUS: AVAILABLE");
    getch(); mainMenu();
}

void restaurantBill() {
    struct Booking b;
    int rNum, found = 0, foodTotal = 0, choice, qty;
    char more;
    FILE *fp = fopen("bookings.dat", "rb");
    system("cls");
    printf("\n\tEnter Room Number: "); scanf("%d", &rNum);
    if(fp != NULL) {
        while(fread(&b, sizeof(struct Booking), 1, fp)) {
            if(b.roomNum == rNum) { found = 1; break; }
        }
        fclose(fp);
    }
    if(!found) { printf("\n\tRoom not booked!"); getch(); mainMenu(); return; }

    do {
        system("cls");
        printf("\n\tGuest: %s | Room: %d", b.guestName, rNum);
        printf("\n\n\t--- FOOD MENU ---");
        printf("\n\t1. Burger (150) 2. Pizza (450) 3. Chicken (120) 4. Drink (40) 5. Coffee (50)");
        printf("\n\tSelect Item: "); scanf("%d", &choice);
        printf("\tQuantity: "); scanf("%d", &qty);
        if(choice == 1) foodTotal += (150 * qty);
        else if(choice == 2) foodTotal += (450 * qty);
        else if(choice == 3) foodTotal += (120 * qty);
        else if(choice == 4) foodTotal += (40 * qty);
        else if(choice == 5) foodTotal += (50 * qty);
        printf("\n\tAdd more? (y/n): "); more = getch();
    } while(more == 'y' || more == 'Y');

    system("cls");
    printf("\n\t--- FINAL BILL ---");
    printf("\n\tRoom Bill: %d\n\tFood Bill: %d\n\tTotal: %d", b.price, foodTotal, b.price + foodTotal);
    getch(); mainMenu();
}

