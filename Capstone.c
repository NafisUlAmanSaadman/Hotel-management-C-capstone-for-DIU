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
int isRoomAvailable(int roomNo);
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
        scanf("%d", &choice);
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
    scanf("%s", pass);
    return strcmp(pass, ADMIN_PASS) == 0;
}

void adminPanel() {
    int choice;
    do {
        printf("\n--- Admin Panel ---\n");
        printf("1. Add Room\n2. Update Room\n3. Delete Room\n4. View Rooms\n");
        printf("5. View Bookings\n6. Revenue Report\n7. Exit Admin Panel\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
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
    if (!f) { printf("File error.\n"); return; }
    printf("Enter Room No: "); scanf("%d", &r.roomNo);
    printf("Enter Room Type: "); scanf("%s", r.type);
    printf("Enter Price per Night: "); scanf("%f", &r.price);
    r.available = 1;
    fprintf(f, "%d,%s,%.2f,%d\n", r.roomNo, r.type, r.price, r.available);
    fclose(f);
    printf("Room added successfully.\n");
}

void updateRoom() {
    int no, found=0;
    Room r;
    FILE *f = fopen("rooms.txt", "r");
    FILE *t = fopen("temp.txt", "w");
    printf("Enter Room No to update: ");
    scanf("%d", &no);
    while (fscanf(f, "%d,%[^,],%f,%d\n", &r.roomNo, r.type, &r.price, &r.available) != EOF) {
        if (r.roomNo == no) {
            found=1;
            printf("Enter new price: "); scanf("%f", &r.price);
        }
        fprintf(t, "%d,%s,%.2f,%d\n", r.roomNo, r.type, r.price, r.available);
    }
    fclose(f); fclose(t);
    remove("rooms.txt"); rename("temp.txt","rooms.txt");
    if(found) printf("Room updated.\n"); else printf("Room not found.\n");
}

void deleteRoom() {
    int no, found=0;
    Room r;
    FILE *f=fopen("rooms.txt","r"), *t=fopen("temp.txt","w");
    printf("Enter Room No to delete: "); scanf("%d",&no);
    while(fscanf(f,"%d,%[^,],%f,%d\n",&r.roomNo,r.type,&r.price,&r.available)!=EOF){
        if(r.roomNo!=no) fprintf(t,"%d,%s,%.2f,%d\n",r.roomNo,r.type,r.price,r.available);
        else found=1;
    }
    fclose(f); fclose(t);
    remove("rooms.txt"); rename("temp.txt","rooms.txt");
    if(found) printf("Room deleted.\n"); else printf("Room not found.\n");
}

void viewRooms() {
    Room r;
    FILE *f=fopen("rooms.txt","r");
    if(!f){printf("No room data.\n");return;}
    printf("\nRoomNo\tType\tPrice\tStatus\n");
    while(fscanf(f,"%d,%[^,],%f,%d\n",&r.roomNo,r.type,&r.price,&r.available)!=EOF)
        printf("%d\t%s\t%.2f\t%s\n",r.roomNo,r.type,r.price,r.available?"Available":"Booked");
    fclose(f);
}

void viewBookings() {
    FILE *f = fopen("bookings.txt", "r");
    if (!f) { printf("\nNo bookings found.\n"); return; }

    Booking b;
    printf("\nID\tName\t\tPhone\t\tRoom\tDays\tTotal\n");
    printf("---------------------------------------------------------------\n");

    while (fscanf(f, "%d,%[^,],%[^,],%d,%d,%f\n",
                  &b.bookingID, b.name, b.phone, &b.roomNo, &b.days, &b.total) == 6) {
        printf("%d\t%-15s\t%-15s\t%d\t%d\t%.2f\n",
               b.bookingID, b.name, b.phone, b.roomNo, b.days, b.total);
    }
    fclose(f);
}

void revenueReport() {
    FILE *f = fopen("bookings.txt", "r");
    if (!f) { printf("\nNo records found.\n"); return; }

    Booking b;
    float sum = 0;
    int count = 0;

    while (fscanf(f, "%d,%[^,],%[^,],%d,%d,%f\n",
                  &b.bookingID, b.name, b.phone, &b.roomNo, &b.days, &b.total) == 6) {
        sum += b.total;
        count++;
    }
    fclose(f);

    printf("\n=== Revenue Report ===\n");
    printf("Total Bookings: %d\n", count);
    printf("Total Revenue: %.2f\n", sum);
}

//  GUEST PANEL
void guestPanel() {
    int choice;
    do {
        printf("\n--- Guest Panel ---\n");
        printf("1. Search Available Rooms\n2. Book Room\n3. Cancel Booking\n");
        printf("4. Check Booking Status\n5. Exit Guest Panel\nEnter choice: ");
        scanf("%d", &choice);
        switch(choice){
            case 1: searchAvailableRoom(); break;
            case 2: makeBooking(); break;
            case 3: cancelBooking(); break;
            case 4: checkBookingStatus(); break;
            case 5: break;
            default: printf("Invalid!\n");
        }
    } while(choice!=5);
}

void searchAvailableRoom() {
    Room r;
    FILE *f=fopen("rooms.txt","r");
    if(!f){printf("No rooms file.\n");return;}
    printf("\nAvailable Rooms:\n");
    printf("RoomNo\tType\tPrice\n");
    while(fscanf(f,"%d,%[^,],%f,%d\n",&r.roomNo,r.type,&r.price,&r.available)!=EOF)
        if(r.available) printf("%d\t%s\t%.2f\n",r.roomNo,r.type,r.price);
    fclose(f);
}

void makeBooking() {
    Booking b; Room r; int roomFound=0;
    printf("Enter Room No to book: "); scanf("%d",&b.roomNo);
    FILE *f=fopen("rooms.txt","r");
    if(!f){printf("Rooms not found.\n");return;}
    while(fscanf(f,"%d,%[^,],%f,%d\n",&r.roomNo,r.type,&r.price,&r.available)!=EOF){
        if(r.roomNo==b.roomNo && r.available==1){
            roomFound=1; break;
        }
    }
    fclose(f);
    if(!roomFound){printf("Room unavailable.\n");return;}
    printf("Enter Name: "); scanf("%s",b.name);
    printf("Enter Phone: "); scanf("%s",b.phone);
    printf("Enter No. of Days: "); scanf("%d",&b.days);
    b.bookingID = generateBookingID();
    b.total = calculateBill(r.price,b.days);
    saveBooking(b);
    updateRoomStatus(b.roomNo,0);
    printf("\nBooking successful! ID: %d\nTotal Bill: %.2f\n",b.bookingID,b.total);
    printf("--- Invoice ---\nName:%s\nRoom:%d\nDays:%d\nTotal:%.2f\n",b.name,b.roomNo,b.days,b.total);
}

void cancelBooking() {
    int id,found=0;
    Booking b;
    FILE *f=fopen("bookings.txt","r"), *t=fopen("temp.txt","w");
    printf("Enter Booking ID to cancel: ");
    scanf("%d",&id);
    while(fscanf(f,"%d,%[^,],%[^,],%d,%d,%f\n",&b.bookingID,b.name,b.phone,&b.roomNo,&b.days,&b.total)!=EOF){
        if(b.bookingID!=id) fprintf(t,"%d,%s,%s,%d,%d,%.2f\n",b.bookingID,b.name,b.phone,b.roomNo,b.days,b.total);
        else {found=1; updateRoomStatus(b.roomNo,1);}
    }
    fclose(f); fclose(t);
    remove("bookings.txt"); rename("temp.txt","bookings.txt");
    if(found) printf("Booking cancelled.\n"); else printf("Booking not found.\n");
}

void checkBookingStatus() {
    int id,found=0;
    Booking b;
    FILE *f=fopen("bookings.txt","r");
    printf("Enter Booking ID: "); scanf("%d",&id);
    while(fscanf(f,"%d,%[^,],%[^,],%d,%d,%f\n",&b.bookingID,b.name,b.phone,&b.roomNo,&b.days,&b.total)!=EOF){
        if(b.bookingID==id){
            printf("Booking Found: %s | Room %d | Total %.2f\n",b.name,b.roomNo,b.total);
            found=1; break;
        }
    }
    fclose(f);
    if(!found) printf("No such booking.\n");
}

//  Utility
int generateBookingID(){
    static int id=1000; return id++;
}

float calculateBill(float price,int days){
    float total=price*days;
    total+=total*TAX_RATE;
    if(days>=5) total-=total*DISCOUNT;
    return total;
}

void saveBooking(Booking b){
    FILE *f=fopen("bookings.txt","a");
    fprintf(f,"%d,%s,%s,%d,%d,%.2f\n",b.bookingID,b.name,b.phone,b.roomNo,b.days,b.total);
    fclose(f);
}

void updateRoomStatus(int roomNo,int status){
    Room r; FILE *f=fopen("rooms.txt","r"), *t=fopen("temp.txt","w");
    while(fscanf(f,"%d,%[^,],%f,%d\n",&r.roomNo,r.type,&r.price,&r.available)!=EOF){
        if(r.roomNo==roomNo) r.available=status;
        fprintf(t,"%d,%s,%.2f,%d\n",r.roomNo,r.type,r.price,r.available);
    }
    fclose(f); fclose(t);
    remove("rooms.txt"); rename("temp.txt","rooms.txt");
}
