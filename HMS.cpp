#include <iostream>
#include <string>
using namespace std;

// ========== CUSTOMER MODULE ==========
struct Customer 
{
    int id;
    string name;
    string contact;
};

Customer customers[20];
int totalcustomer = 0;

void addcustomer() 
{
    if(totalcustomer >= 20) {
        cout << "Customer list is full!\n";
        return;
    }
    
    customers[totalcustomer].id = totalcustomer + 1;
    cout << "Enter customer name: ";
    getline(cin, customers[totalcustomer].name);
    cout << "Enter customer contact: ";
    getline(cin, customers[totalcustomer].contact);
    totalcustomer++;
    cout << "Customer added successfully!\n";
}

void showCustomer() 
{
    if (totalcustomer == 0) 
    {
        cout << "No customer found!\n";
        return;
    }
    
    cout << "\n========== CUSTOMER LIST ==========\n";
    for (int i = 0; i < totalcustomer; i++) 
    {
        cout << "ID: " << customers[i].id;
        cout << " | Name: " << customers[i].name;
        cout << " | Contact: " << customers[i].contact << endl;
    }
}

void updateCustomer() 
{
    int id;
    cout << "Enter Customer ID to Update: ";
    cin >> id;

    for (int i = 0; i < totalcustomer; i++) 
    {
        if (customers[i].id == id) 
        {
            cout << "New Name: ";
            getline(cin, customers[i].name);
            cout << "New Contact: ";
            getline(cin, customers[i].contact);
            cout << "Customer Updated!\n";
            return;
        }
    }
    cout << "Customer Not Found!\n";
}

void deleteCustomer() 
{
    int id;
    cout << "Enter Customer ID to Delete: ";
    cin >> id;
    
    for (int i = 0; i < totalcustomer; i++) 
    {
        if (customers[i].id == id) 
        {
            for (int j = i; j < totalcustomer - 1; j++)
                customers[j] = customers[j + 1];
            totalcustomer--;
            cout << "Customer Deleted!\n";
            return;
        }
    }
    cout << "Customer Not Found!\n";
}

// ========== ROOM MODULE ==========
struct Room 
{
    int number;
    string type;
    string status; // Available, Booked, Out of Service
    float price;
};

Room Rooms[21];
int sizeR = 0;

void showRoom() 
{
    if(sizeR == 0) {
        cout << "No rooms available!\n";
        return;
    }
    
    cout << "\n========== ROOM LIST ==========\n";
    for (int i = 0; i < sizeR; i++) 
    {
        cout << "Room No: " << Rooms[i].number;
        cout << " | Type: " << Rooms[i].type;
        cout << " | Price: RM " << Rooms[i].price;
        cout << " | Status: " << Rooms[i].status << endl;
    }
}

void showAvailableRooms() 
{
    int found = 0;
    cout << "\n========== AVAILABLE ROOMS ==========\n";
    for (int i = 0; i < sizeR; i++) 
    {
        if (Rooms[i].status == "Available") 
        {
            cout << "Room No: " << Rooms[i].number;
            cout << " | Type: " << Rooms[i].type;
            cout << " | Price: RM " << Rooms[i].price << endl;
            found = 1;
        }
    }
    if(found == 0)
        cout << "No available rooms!\n";
}

void addRoom() 
{
    if(sizeR >= 21) {
        cout << "Room list is full!\n";
        return;
    }
    
    cout << "Enter Room Number: ";
    cin >> Rooms[sizeR].number;
    cout << "Enter Room Type (Single/Double/Triple): ";
    getline(cin, Rooms[sizeR].type);
    
    cout << "Enter Room Status (Available/Booked/Out of Service): ";
    getline(cin, Rooms[sizeR].status);
    
    // Set price based on type
    if(Rooms[sizeR].type == "Single" || Rooms[sizeR].type == "single")
        Rooms[sizeR].price = 1500.0;
    else if(Rooms[sizeR].type == "Double" || Rooms[sizeR].type == "double")
        Rooms[sizeR].price = 2500.0;
    else if(Rooms[sizeR].type == "Triple" || Rooms[sizeR].type == "triple")
        Rooms[sizeR].price = 3500.0;
    else
        Rooms[sizeR].price = 2000.0;
    
    sizeR++;
    cout << "Room added successfully!\n";
}

void updateRoom() 
{
    showRoom();
    int n;
    cout << "Enter the room number to update: ";
    cin >> n;

    for (int i = 0; i < sizeR; i++) 
    {
        if (Rooms[i].number == n) 
        {
            cout << "New Room Type (Single/Double/Triple): ";
            getline(cin, Rooms[i].type);
            
            cout << "New Status (Available/Booked/Out of Service): ";
            getline(cin, Rooms[i].status);
            
            // Update price based on type
            if(Rooms[i].type == "Single" || Rooms[i].type == "single")
                Rooms[i].price = 1500.0;
            else if(Rooms[i].type == "Double" || Rooms[i].type == "double")
                Rooms[i].price = 2500.0;
            else if(Rooms[i].type == "Triple" || Rooms[i].type == "triple")
                Rooms[i].price = 3500.0;
            
            cout << "Room Updated!\n";
            return;
        }
    }
    cout << "Room not found!\n";
}

void deleteRoom() 
{
    int n;
    cout << "Enter room number to delete: ";
    cin >> n;

    for (int i = 0; i < sizeR; i++) 
    {
        if (Rooms[i].number == n) 
        {
            for (int j = i; j < sizeR - 1; j++)
                Rooms[j] = Rooms[j + 1];
            sizeR--;
            cout << "Room Deleted!\n";
            return;
        }
    }
    cout << "Room not found!\n";
}

// ========== BOOKING FORWARD DECLARATIONS ==========
void readbookings();
void updatebookings();
void deletebooking();
void createbooking();

// ========== BOOKING MODULE ==========
struct Booking 
{
    int id;
    string guestname;
    int roomnumber;
    string roomtype;
    string date;
    float amount;
};

Booking bookings[20];
int totalbookings = 0;
int nextid = 1;

void createbooking() 
{
    if(totalbookings >= 20) {
        cout << "Booking list is full!\n";
        return;
    }
    
    // Show available rooms
    showAvailableRooms();
    
    // Check if any room is actually available to book
    int availableCount = 0;
    for(int i = 0; i < sizeR; i++) {
        if(Rooms[i].status == "Available") availableCount++;
    }
    if(availableCount == 0) {
        cout << "No available rooms to book!\n";
        return;
    }
    
    int roomNum;
    cout << "\nEnter room number to book: ";
    cin >> roomNum;
    
    // Find the room
    int roomIndex = -1;
    for(int i = 0; i < sizeR; i++) {
        if(Rooms[i].number == roomNum) {
            roomIndex = i;
            break;
        }
    }
    
    if(roomIndex == -1) {
        cout << "Room not found!\n";
        return;
    }
    
    if(Rooms[roomIndex].status != "Available") {
        cout << "Room is not available!\n";
        return;
    }
    
    // Create booking
    bookings[totalbookings].id = nextid++;
    bookings[totalbookings].roomnumber = roomNum;
    bookings[totalbookings].roomtype = Rooms[roomIndex].type;
    bookings[totalbookings].amount = Rooms[roomIndex].price;
    
    cout << "Enter guest name: ";
    getline(cin, bookings[totalbookings].guestname);
    cout << "Enter date (DD/MM/YYYY): ";
    getline(cin, bookings[totalbookings].date);
    
    // Update room status to Booked
    Rooms[roomIndex].status = "Booked";
    
    totalbookings++;
    cout << "\n========================================\n";
    cout << "Booking created successfully!\n";
    cout << "Booking ID: " << bookings[totalbookings-1].id << endl;
    cout << "Room: " << roomNum << " (" << bookings[totalbookings-1].roomtype << ")" << endl;
    cout << "Amount: RM " << bookings[totalbookings-1].amount << endl;
    cout << "========================================\n";
}

void readbookings() 
{
    if (totalbookings == 0) 
    {
        cout << "No bookings found.\n";
        return;
    }
    
    cout << "\n========== BOOKING LIST ==========\n";
    for (int i = 0; i < totalbookings; i++) 
    {
        cout << "ID: " << bookings[i].id;
        cout << " | Room: " << bookings[i].roomnumber;
        cout << " (" << bookings[i].roomtype << ")";
        cout << " | Guest: " << bookings[i].guestname;
        cout << " | Date: " << bookings[i].date;
        cout << " | Amount: RM " << bookings[i].amount << endl;
    }
}

void updatebookings() 
{
    int id;
    cout << "Enter Booking ID to update: ";
    cin >> id;

    for (int i = 0; i < totalbookings; i++) 
    {
        if (bookings[i].id == id) 
        {
            cout << "New guest name: ";
            getline(cin, bookings[i].guestname);
            cout << "New date (DD/MM/YYYY): ";
            getline(cin, bookings[i].date);
            cout << "Booking updated!\n";
            return;
        }
    }
    cout << "Booking not found!\n";
}

void deletebooking() 
{
    int id;
    cout << "Enter Booking ID to delete: ";
    cin >> id;

    for (int i = 0; i < totalbookings; i++) 
    {
        if (bookings[i].id == id) 
        {
            // Free the room - set status back to Available
            int roomNum = bookings[i].roomnumber;
            for(int j = 0; j < sizeR; j++) {
                if(Rooms[j].number == roomNum) {
                    Rooms[j].status = "Available";
                    break;
                }
            }
            
            // Delete booking
            for (int j = i; j < totalbookings - 1; j++)
                bookings[j] = bookings[j + 1];
            totalbookings--;
            cout << "Booking deleted and room is now available!\n";
            return;
        }
    }
    cout << "Booking not found!\n";
}

// ========== BILLING MODULE ==========
struct Payment 
{
    int id;
    int bookingID;
    string guestname;
    float amount;
    string method; 
    string status; // Paid/Pending
};

Payment payments[20];
int totalPayments = 0;
int nextPaymentID = 1;

void addPayment() 
{
    if (totalPayments >= 20) {
        cout << "Payment record limit reached!\n";
        return;
    }
    
    if(totalbookings == 0) {
        cout << "No bookings found! Create a booking first.\n";
        return;
    }
    
    // Show all bookings
    readbookings();
    
    int bookingID;
    cout << "\nEnter Booking ID for payment: ";
    cin >> bookingID;
    
    // Find booking
    int bookingIndex = -1;
    for(int i = 0; i < totalbookings; i++) {
        if(bookings[i].id == bookingID) {
            bookingIndex = i;
            break;
        }
    }
    
    if(bookingIndex == -1) {
        cout << "Booking not found!\n";
        return;
    }
    
    Payment payment;
    payment.id = nextPaymentID++;
    payment.bookingID = bookingID;
    payment.guestname = bookings[bookingIndex].guestname;
    payment.amount = bookings[bookingIndex].amount;
    
    cout << "Amount to pay: RM " << payment.amount << endl;
    cout << "Enter payment method (Cash/Card/Transfer): ";
    getline(cin, payment.method);
    
    payment.status = "Paid";
    
    payments[totalPayments++] = payment;
    
    cout << "\n========================================\n";
    cout << "Payment recorded successfully!\n";
    cout << "Payment ID: " << payment.id << endl;
    cout << "Amount: RM " << payment.amount << endl;
    cout << "Method: " << payment.method << endl;
    cout << "========================================\n";
}

void showPayments() 
{
    if (totalPayments == 0) {
        cout << "\nNo payments recorded.\n";
        return;
    }

    cout << "\n========== PAYMENT LIST ==========\n";
    for (int i = 0; i < totalPayments; i++) {
        cout << "Payment ID: " << payments[i].id;
        cout << " | Booking ID: " << payments[i].bookingID;
        cout << " | Guest: " << payments[i].guestname;
        cout << " | Amount: RM " << payments[i].amount;
        cout << " | Method: " << payments[i].method;
        cout << " | Status: " << payments[i].status << endl;
    }
}

void updatePayment() 
{
    int id;
    cout << "\nEnter Payment ID to update: ";
    cin >> id;

    for (int i = 0; i < totalPayments; i++) {
        if (payments[i].id == id) {
            cout << "Enter new payment method: ";
            getline(cin, payments[i].method);
            
            cout << "Enter new status (Paid/Pending): ";
            getline(cin, payments[i].status);

            cout << "Payment updated!\n";
            return;
        }
    }
    cout << "Payment not found!\n";
}

void deletePayment() 
{
    int id;
    cout << "\nEnter Payment ID to delete: ";
    cin >> id;

    for (int i = 0; i < totalPayments; i++) {
        if (payments[i].id == id) {
            for (int j = i; j < totalPayments - 1; j++)
                payments[j] = payments[j + 1];

            totalPayments--;
            cout << "Payment deleted!\n";
            return;
        }
    }
    cout << "Payment not found!\n";
}

// ========== MAIN MENU SYSTEM ==========
int main() 
{
    int mainChoice;

    do 
    {
        cout << "\n========================================\n";
        cout << "     HOTEL MANAGEMENT SYSTEM\n";
        cout << "========================================\n";
        cout << "1. Customer Module\n";
        cout << "2. Room Module\n";
        cout << "3. Booking Module\n";
        cout << "4. Billing Module\n";
        cout << "5. Exit\n";
        cout << "========================================\n";
        cout << "Enter choice: ";
        cin >> mainChoice;

        if (mainChoice == 1) 
        {
            int c;
            do 
            {
                cout << "\n----- CUSTOMER MENU -----\n";
                cout << "1. Add Customer\n";
                cout << "2. Show All Customers\n";
                cout << "3. Update Customer\n";
                cout << "4. Delete Customer\n";
                cout << "5. Back to Main Menu\n";
                cout << "Enter choice: ";
                cin >> c;
                cin.ignore();

                switch (c) 
                {
                    case 1: addcustomer(); break;
                    case 2: showCustomer(); break;
                    case 3: updateCustomer(); break;
                    case 4: deleteCustomer(); break;
                    case 5: break;
                    default: cout << "Invalid choice!\n";
                }
            } 
            while (c != 5);
        }

        else if (mainChoice == 2) 
        {
            int r;
            do 
            {
                cout << "\n----- ROOM MENU -----\n";
                cout << "1. Add Room\n";
                cout << "2. Show All Rooms\n";
                cout << "3. Show Available Rooms\n";
                cout << "4. Update Room\n";
                cout << "5. Delete Room\n";
                cout << "6. Back to Main Menu\n";
                cout << "Enter choice: ";
                cin >> r;
                cin.ignore();

                switch (r) 
                {
                    case 1: addRoom(); break;
                    case 2: showRoom(); break;
                    case 3: showAvailableRooms(); break;
                    case 4: updateRoom(); break;
                    case 5: deleteRoom(); break;
                    case 6: break;
                    default: cout << "Invalid choice!\n";
                }
            } 
            while (r != 6);
        }

        else if (mainChoice == 3) 
        {
            int b;
            do 
            {
                cout << "\n----- BOOKING MENU -----\n";
                cout << "1. Create Booking\n";
                cout << "2. Show All Bookings\n";
                cout << "3. Update Booking\n";
                cout << "4. Cancel Booking\n";
                cout << "5. Back to Main Menu\n";
                cout << "Enter choice: ";
                cin >> b;
                cin.ignore();

                switch (b) 
                {
                    case 1: createbooking(); break;
                    case 2: readbookings(); break;
                    case 3: updatebookings(); break;
                    case 4: deletebooking(); break;
                    case 5: break;
                    default: cout << "Invalid choice!\n";
                }
            } 
            while (b != 5);
        }

        else if (mainChoice == 4) 
        {
            int bill;
            do 
            {
                cout << "\n----- BILLING MENU -----\n";
                cout << "1. Add Payment\n";
                cout << "2. Show All Payments\n";
                cout << "3. Update Payment\n";
                cout << "4. Delete Payment\n";
                cout << "5. Back to Main Menu\n";
                cout << "Enter choice: ";
                cin >> bill;
                cin.ignore();

                switch (bill) 
                {
                    case 1: addPayment(); break;
                    case 2: showPayments(); break;
                    case 3: updatePayment(); break;
                    case 4: deletePayment(); break;
                    case 5: break;
                    default: cout << "Invalid choice!\n";
                }
            } 
            while (bill != 5);
        }
        
        else if(mainChoice == 5) 
        {
            cout << "\nThank you for using Hotel Management System!\n";
        }
        
        else 
        {
            cout << "\nInvalid choice! Please try again.\n";
        }
    } 
    while(mainChoice != 5);

    return 0;
}