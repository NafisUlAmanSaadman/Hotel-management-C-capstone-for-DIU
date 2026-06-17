#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ADMIN_PASS "admin123"
#define TAX_RATE 0.15
#define DISCOUNT 0.05

typedef struct {
    int roomNo;
    char type[20];
    float price;
    int available; // 1 = available, 0 = booked
} Room;

typedef struct {
    int bookingID;
    char name[50];
    char phone[20];
    int roomNo;
    int days;
    float total;
} Booking;

// Functions
int adminLogin();
void adminPanel();
void guestPanel();
void addRoom();
void updateRoom();
void deleteRoom();
void viewRooms();
void viewBookings();
void revenueReport();
void searchAvailableRoom();
void makeBooking();
void cancelBooking();
void checkBookingStatus();
void checkOutBooking();

// Utility & Safety Helpers
void clearInputBuffer();
void getString(char *buffer, int maxLength);
void getInt(int *val);
void getFloat(float *val);
int isRoomAvailable(int roomNo);
int roomExists(int roomNo);
int isRoomBookedInActiveBookings(int roomNo);
float calculateBill(float price, int days);
int generateBookingID();
void saveBooking(Booking b);
void updateRoomStatus(int roomNo, int status);

//  MAIN FUNCTION
int main() {
    int choice;
    do {
        printf("\n=== Hotel Reservation Management System ===\n");
        printf(" 1. Admin Panel\n 2. Guest Panel\n 3. Exit\nEnter choice: ");
        getInt(&choice);
        switch (choice) {
            case 1:
                if (adminLogin()) adminPanel();
                else printf("Access Denied!\n");
                break;
            case 2:
                guestPanel();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 3);
    return 0;
}

//  ADMIN PANEL
int adminLogin() {
    char pass[20];
    printf("Enter Admin Password: ");
    getString(pass, sizeof(pass));
    return strcmp(pass, ADMIN_PASS) == 0;
}

void adminPanel() {
    int choice;
    do {
        printf("\n--- Admin Panel ---\n");
        printf("1. Add Room\n2. Update Room\n3. Delete Room\n4. View Rooms\n");
        printf("5. View Bookings\n6. Revenue Report\n7. Exit Admin Panel\n");
        printf("Enter choice: ");
        getInt(&choice);
        switch (choice) {
            case 1: addRoom(); break;
            case 2: updateRoom(); break;
            case 3: deleteRoom(); break;
            case 4: viewRooms(); break;
            case 5: viewBookings(); break;
            case 6: revenueReport(); break;
            case 7: break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 7);
}

void addRoom() {
    Room r;
    FILE *f = fopen("rooms.txt", "a");
    if (!f) { printf("File error opening rooms.txt.\n"); return; }
    
    printf("Enter Room No: ");
    getInt(&r.roomNo);
    
    if (roomExists(r.roomNo)) {
        printf("Error: Room number already exists!\n");
        fclose(f);
        return;
    }
    
    printf("Enter Room Type: ");
    getString(r.type, sizeof(r.type));
    
    printf("Enter Price per Night: ");
    getFloat(&r.price);
    if (r.price < 0) {
        printf("Price cannot be negative.\n");
        fclose(f);
        return;
    }
    
    r.available = 1;
    fprintf(f, "%d,%s,%.2f,%d\n", r.roomNo, r.type, r.price, r.available);
    fclose(f);
    printf("Room added successfully.\n");
}

void updateRoom() {
    int no, found = 0;
    Room r;
    FILE *f = fopen("rooms.txt", "r");
    FILE *t = fopen("temp.txt", "w");
    if (!f || !t) {
        printf("Error opening database files.\n");
        if (f) fclose(f);
        if (t) fclose(t);
        return;
    }
    
    printf("Enter Room No to update: ");
    getInt(&no);
    
    if (isRoomBookedInActiveBookings(no)) {
        printf("Cannot update a room that is currently booked!\n");
        fclose(f); fclose(t);
        remove("temp.txt");
        return;
    }
    
    while (fscanf(f, "%d,%[^,],%f,%d\n", &r.roomNo, r.type, &r.price, &r.available) != EOF) {
        if (r.roomNo == no) {
            found = 1;
            printf("Enter new price: ");
            getFloat(&r.price);
            if (r.price < 0) {
                printf("Price cannot be negative. Aborting update.\n");
                fclose(f); fclose(t);
                remove("temp.txt");
                return;
            }
        }
        fprintf(t, "%d,%s,%.2f,%d\n", r.roomNo, r.type, r.price, r.available);
    }
    fclose(f); fclose(t);
    remove("rooms.txt");
    rename("temp.txt", "rooms.txt");
    if (found) printf("Room updated.\n"); else printf("Room not found.\n");
}

void deleteRoom() {
    int no, found = 0;
    Room r;
    FILE *f = fopen("rooms.txt", "r");
    FILE *t = fopen("temp.txt", "w");
    if (!f || !t) {
        printf("Error opening database files.\n");
        if (f) fclose(f);
        if (t) fclose(t);
        return;
    }
    
    printf("Enter Room No to delete: ");
    getInt(&no);
    
    if (isRoomBookedInActiveBookings(no)) {
        printf("Cannot delete a room that is currently booked!\n");
        fclose(f); fclose(t);
        remove("temp.txt");
        return;
    }
    
    while (fscanf(f, "%d,%[^,],%f,%d\n", &r.roomNo, r.type, &r.price, &r.available) != EOF) {
        if (r.roomNo != no) {
            fprintf(t, "%d,%s,%.2f,%d\n", r.roomNo, r.type, r.price, r.available);
        } else {
            found = 1;
        }
    }
    fclose(f); fclose(t);
    remove("rooms.txt");
    rename("temp.txt", "rooms.txt");
    if (found) printf("Room deleted.\n"); else printf("Room not found.\n");
}

void viewRooms() {
    Room r;
    FILE *f = fopen("rooms.txt", "r");
    if (!f) { printf("No room data found. Add rooms first.\n"); return; }
    
    printf("\n+----------+----------------------+------------+------------+\n");
    printf("| Room No  | Type                 | Price/Night| Status     |\n");
    printf("+----------+----------------------+------------+------------+\n");
    while (fscanf(f, "%d,%[^,],%f,%d\n", &r.roomNo, r.type, &r.price, &r.available) != EOF) {
        printf("| %-8d | %-20s | %-10.2f | %-10s |\n",
               r.roomNo, r.type, r.price, r.available ? "Available" : "Booked");
    }
    printf("+----------+----------------------+------------+------------+\n");
    fclose(f);
}

void viewBookings() {
    FILE *f = fopen("bookings.txt", "r");
    if (!f) { printf("\nNo active bookings found.\n"); return; }

    Booking b;
    printf("\nActive Bookings:\n");
    printf("+------+----------------------+----------------------+------+------+------------+\n");
    printf("| ID   | Guest Name           | Phone                | Room | Days | Total Bill |\n");
    printf("+------+----------------------+----------------------+------+------+------------+\n");

    while (fscanf(f, "%d,%[^,],%[^,],%d,%d,%f\n",
                  &b.bookingID, b.name, b.phone, &b.roomNo, &b.days, &b.total) == 6) {
        printf("| %-4d | %-20s | %-20s | %-4d | %-4d | %-10.2f |\n",
               b.bookingID, b.name, b.phone, b.roomNo, b.days, b.total);
    }
    printf("+------+----------------------+----------------------+------+------+------------+\n");
    fclose(f);
}

void revenueReport() {
    Booking b;
    float sum = 0;
    int count = 0;

    // Read from bookings.txt (active stays)
    FILE *f = fopen("bookings.txt", "r");
    if (f) {
        while (fscanf(f, "%d,%[^,],%[^,],%d,%d,%f\n",
                      &b.bookingID, b.name, b.phone, &b.roomNo, &b.days, &b.total) == 6) {
            sum += b.total;
            count++;
        }
        fclose(f);
    }

    // Read from history.txt (completed stays)
    FILE *fh = fopen("history.txt", "r");
    if (fh) {
        while (fscanf(fh, "%d,%[^,],%[^,],%d,%d,%f\n",
                      &b.bookingID, b.name, b.phone, &b.roomNo, &b.days, &b.total) == 6) {
            sum += b.total;
            count++;
        }
        fclose(fh);
    }

    printf("\n=== Revenue Report ===\n");
    printf("Total Transactions (Active + Completed): %d\n", count);
    printf("Total Gross Revenue: %.2f\n", sum);
}

//  GUEST PANEL
void guestPanel() {
    int choice;
    do {
        printf("\n--- Guest Panel ---\n");
        printf("1. Search Available Rooms\n2. Book Room\n3. Cancel Booking\n");
        printf("4. Check Booking Status\n5. Check-Out\n6. Exit Guest Panel\nEnter choice: ");
        getInt(&choice);
        switch (choice) {
            case 1: searchAvailableRoom(); break;
            case 2: makeBooking(); break;
            case 3: cancelBooking(); break;
            case 4: checkBookingStatus(); break;
            case 5: checkOutBooking(); break;
            case 6: break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 6);
}

void searchAvailableRoom() {
    Room r;
    FILE *f = fopen("rooms.txt", "r");
    if (!f) { printf("No rooms database found.\n"); return; }
    printf("\nAvailable Rooms:\n");
    printf("+----------+----------------------+------------+\n");
    printf("| Room No  | Type                 | Price/Night|\n");
    printf("+----------+----------------------+------------+\n");
    while (fscanf(f, "%d,%[^,],%f,%d\n", &r.roomNo, r.type, &r.price, &r.available) != EOF) {
        if (r.available) {
            printf("| %-8d | %-20s | %-10.2f |\n", r.roomNo, r.type, r.price);
        }
    }
    printf("+----------+----------------------+------------+\n");
    fclose(f);
}

void makeBooking() {
    Booking b;
    Room r;
    int roomFound = 0;
    
    printf("Enter Room No to book: ");
    getInt(&b.roomNo);
    
    FILE *f = fopen("rooms.txt", "r");
    if (!f) {
        printf("No room database found.\n");
        return;
    }
    while (fscanf(f, "%d,%[^,],%f,%d\n", &r.roomNo, r.type, &r.price, &r.available) != EOF) {
        if (r.roomNo == b.roomNo) {
            roomFound = 1;
            if (r.available == 0) {
                printf("Room is already booked!\n");
                fclose(f);
                return;
            }
            break;
        }
    }
    fclose(f);
    
    if (!roomFound) {
        printf("Room number not found.\n");
        return;
    }
    
    printf("Enter Guest Name: ");
    getString(b.name, sizeof(b.name));
    
    printf("Enter Phone Number: ");
    getString(b.phone, sizeof(b.phone));
    
    printf("Enter Number of Days: ");
    getInt(&b.days);
    if (b.days <= 0) {
        printf("Invalid number of days.\n");
        return;
    }
    
    b.bookingID = generateBookingID();
    b.total = calculateBill(r.price, b.days);
    saveBooking(b);
    updateRoomStatus(b.roomNo, 0);
    
    printf("\nBooking successful! ID: %d\nTotal Bill: %.2f\n", b.bookingID, b.total);
    printf("--- Invoice ---\nName: %s\nRoom: %d\nDays: %d\nTotal: %.2f\n", b.name, b.roomNo, b.days, b.total);
}

void cancelBooking() {
    int id, found = 0;
    Booking b;
    FILE *f = fopen("bookings.txt", "r");
    FILE *t = fopen("temp.txt", "w");
    if (!f || !t) {
        printf("Error opening bookings database.\n");
        if (f) fclose(f);
        if (t) fclose(t);
        return;
    }
    printf("Enter Booking ID to cancel: ");
    getInt(&id);
    while (fscanf(f, "%d,%[^,],%[^,],%d,%d,%f\n", &b.bookingID, b.name, b.phone, &b.roomNo, &b.days, &b.total) == 6) {
        if (b.bookingID != id) {
            fprintf(t, "%d,%s,%s,%d,%d,%.2f\n", b.bookingID, b.name, b.phone, b.roomNo, b.days, b.total);
        } else {
            found = 1;
            updateRoomStatus(b.roomNo, 1);
        }
    }
    fclose(f); fclose(t);
    remove("bookings.txt");
    rename("temp.txt", "bookings.txt");
    if (found) printf("Booking cancelled.\n"); else printf("Booking not found.\n");
}

void checkBookingStatus() {
    int id, found = 0;
    Booking b;
    FILE *f = fopen("bookings.txt", "r");
    if (!f) {
        printf("No bookings found.\n");
        return;
    }
    printf("Enter Booking ID: ");
    getInt(&id);
    while (fscanf(f, "%d,%[^,],%[^,],%d,%d,%f\n", &b.bookingID, b.name, b.phone, &b.roomNo, &b.days, &b.total) == 6) {
        if (b.bookingID == id) {
            printf("\nActive Booking Found:\n");
            printf("Guest Name  : %s\n", b.name);
            printf("Phone Number: %s\n", b.phone);
            printf("Room Number : %d\n", b.roomNo);
            printf("Days Booked : %d\n", b.days);
            printf("Total Bill  : %.2f\n", b.total);
            found = 1;
            break;
        }
    }
    fclose(f);
    
    if (!found) {
        // Check history file
        FILE *fh = fopen("history.txt", "r");
        if (fh) {
            while (fscanf(fh, "%d,%[^,],%[^,],%d,%d,%f\n", &b.bookingID, b.name, b.phone, &b.roomNo, &b.days, &b.total) == 6) {
                if (b.bookingID == id) {
                    printf("\nCompleted Stay Booking Found (Checked Out):\n");
                    printf("Guest Name  : %s\n", b.name);
                    printf("Phone Number: %s\n", b.phone);
                    printf("Room Number : %d\n", b.roomNo);
                    printf("Days Booked : %d\n", b.days);
                    printf("Total Paid  : %.2f\n", b.total);
                    found = 1;
                    break;
                }
            }
            fclose(fh);
        }
    }
    
    if (!found) printf("No such booking found.\n");
}

void checkOutBooking() {
    int id, found = 0;
    Booking b;
    FILE *f = fopen("bookings.txt", "r");
    FILE *t = fopen("temp.txt", "w");
    if (!f) {
        printf("No active bookings found.\n");
        if (t) fclose(t);
        return;
    }
    if (!t) {
        printf("Error: Could not perform check-out operation.\n");
        fclose(f);
        return;
    }
    printf("Enter Booking ID for Check-Out: ");
    getInt(&id);
    while (fscanf(f, "%d,%[^,],%[^,],%d,%d,%f\n", &b.bookingID, b.name, b.phone, &b.roomNo, &b.days, &b.total) == 6) {
        if (b.bookingID == id) {
            found = 1;
            // Free the room status
            updateRoomStatus(b.roomNo, 1);
            // Save to history.txt
            FILE *fh = fopen("history.txt", "a");
            if (fh) {
                fprintf(fh, "%d,%s,%s,%d,%d,%.2f\n", b.bookingID, b.name, b.phone, b.roomNo, b.days, b.total);
                fclose(fh);
            }
            printf("\n--- Check-Out Successful ---\n");
            printf("Guest: %s\nRoom: %d\nTotal Paid: %.2f\nThank you for staying with us!\n", b.name, b.roomNo, b.total);
        } else {
            fprintf(t, "%d,%s,%s,%d,%d,%.2f\n", b.bookingID, b.name, b.phone, b.roomNo, b.days, b.total);
        }
    }
    fclose(f); fclose(t);
    remove("bookings.txt");
    rename("temp.txt", "bookings.txt");
    if (!found) {
        printf("Booking ID not found.\n");
    }
}

//  Utility
int generateBookingID() {
    int maxID = 999;
    Booking b;
    FILE *f = fopen("bookings.txt", "r");
    if (f) {
        while (fscanf(f, "%d,%[^,],%[^,],%d,%d,%f\n", &b.bookingID, b.name, b.phone, &b.roomNo, &b.days, &b.total) == 6) {
            if (b.bookingID > maxID) {
                maxID = b.bookingID;
            }
        }
        fclose(f);
    }
    FILE *fh = fopen("history.txt", "r");
    if (fh) {
        while (fscanf(fh, "%d,%[^,],%[^,],%d,%d,%f\n", &b.bookingID, b.name, b.phone, &b.roomNo, &b.days, &b.total) == 6) {
            if (b.bookingID > maxID) {
                maxID = b.bookingID;
            }
        }
        fclose(fh);
    }
    return maxID + 1;
}

float calculateBill(float price, int days) {
    float total = price * days;
    total += total * TAX_RATE;
    if (days >= 5) total -= total * DISCOUNT;
    return total;
}

void saveBooking(Booking b) {
    FILE *f = fopen("bookings.txt", "a");
    if (f) {
        fprintf(f, "%d,%s,%s,%d,%d,%.2f\n", b.bookingID, b.name, b.phone, b.roomNo, b.days, b.total);
        fclose(f);
    }
}

void updateRoomStatus(int roomNo, int status) {
    Room r;
    FILE *f = fopen("rooms.txt", "r");
    FILE *t = fopen("temp.txt", "w");
    if (!f || !t) {
        if (f) fclose(f);
        if (t) fclose(t);
        return;
    }
    while (fscanf(f, "%d,%[^,],%f,%d\n", &r.roomNo, r.type, &r.price, &r.available) != EOF) {
        if (r.roomNo == roomNo) r.available = status;
        fprintf(t, "%d,%s,%.2f,%d\n", r.roomNo, r.type, r.price, r.available);
    }
    fclose(f); fclose(t);
    remove("rooms.txt");
    rename("temp.txt", "rooms.txt");
}

int isRoomAvailable(int roomNo) {
    FILE *f = fopen("rooms.txt", "r");
    if (!f) return 0;
    Room r;
    int available = 0;
    while (fscanf(f, "%d,%[^,],%f,%d\n", &r.roomNo, r.type, &r.price, &r.available) != EOF) {
        if (r.roomNo == roomNo) {
            available = r.available;
            break;
        }
    }
    fclose(f);
    return available;
}

int roomExists(int roomNo) {
    FILE *f = fopen("rooms.txt", "r");
    if (!f) return 0;
    Room r;
    int found = 0;
    while (fscanf(f, "%d,%[^,],%f,%d\n", &r.roomNo, r.type, &r.price, &r.available) != EOF) {
        if (r.roomNo == roomNo) {
            found = 1;
            break;
        }
    }
    fclose(f);
    return found;
}

int isRoomBookedInActiveBookings(int roomNo) {
    FILE *f = fopen("bookings.txt", "r");
    if (!f) return 0;
    Booking b;
    int booked = 0;
    while (fscanf(f, "%d,%[^,],%[^,],%d,%d,%f\n", &b.bookingID, b.name, b.phone, &b.roomNo, &b.days, &b.total) == 6) {
        if (b.roomNo == roomNo) {
            booked = 1;
            break;
        }
    }
    fclose(f);
    return booked;
}

// Safety Helpers
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void getString(char *buffer, int maxLength) {
    fgets(buffer, maxLength, stdin);
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        clearInputBuffer();
    }
}

void getInt(int *val) {
    while (scanf("%d", val) != 1) {
        printf("Invalid input. Please enter an integer: ");
        clearInputBuffer();
    }
    clearInputBuffer();
}

void getFloat(float *val) {
    while (scanf("%f", val) != 1) {
        printf("Invalid input. Please enter a valid number: ");
        clearInputBuffer();
    }
    clearInputBuffer();
}
