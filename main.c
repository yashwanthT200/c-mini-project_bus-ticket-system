#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROUTES 3
#define CAPACITY 20
#define MAX_TICKETS 500

typedef struct {
    int id;
    char origin[30];
    char dest[30];
    float fare;
    int seats[CAPACITY]; // 0 if free, 1 if booked
} Route;

typedef struct {
    int ticketId;
    char name[50];
    int routeId;
    int seatNumber; // 1 to CAPACITY
    int status; // 1 for Active, 0 for Cancelled
} Ticket;

Route routes[MAX_ROUTES];
Ticket tickets[MAX_TICKETS];
int ticketCount = 0;
int nextTicketId = 1001;

void initRoutes();
void loadData();
void saveData();
void displayRoutes();
void bookTicket();
void cancelTicket();
void searchTicket();
void dailyReport();

int main() {
    int choice;
    loadData();

    while(1) {
        printf("\n=========================================\n");
        printf("  BUS TICKET RESERVATION SYSTEM\n");
        printf("=========================================\n");
        printf("1. Display Routes & Available Seats\n");
        printf("2. Book a Ticket\n");
        printf("3. Cancel a Ticket\n");
        printf("4. Search Ticket Details\n");
        printf("5. Daily Collection Report\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            // clear input buffer
            while(getchar() != '\n');
            continue;
        }

        switch(choice) {
            case 1: displayRoutes(); break;
            case 2: bookTicket(); break;
            case 3: cancelTicket(); break;
            case 4: searchTicket(); break;
            case 5: dailyReport(); break;
            case 6: 
                saveData();
                printf("Thank you for using the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

void initRoutes() {
    routes[0].id = 1; strcpy(routes[0].origin, "New York"); strcpy(routes[0].dest, "Boston"); routes[0].fare = 35.0;
    routes[1].id = 2; strcpy(routes[1].origin, "Los Angeles"); strcpy(routes[1].dest, "San Francisco"); routes[1].fare = 45.0;
    routes[2].id = 3; strcpy(routes[2].origin, "Chicago"); strcpy(routes[2].dest, "Detroit"); routes[2].fare = 30.0;
    
    for(int i = 0; i < MAX_ROUTES; i++) {
        for(int j = 0; j < CAPACITY; j++) {
            routes[i].seats[j] = 0;
        }
    }
}

void loadData() {
    FILE *fp = fopen("bus_data.dat", "rb");
    if(fp) {
        fread(routes, sizeof(Route), MAX_ROUTES, fp);
        fread(&ticketCount, sizeof(int), 1, fp);
        fread(&nextTicketId, sizeof(int), 1, fp);
        fread(tickets, sizeof(Ticket), ticketCount, fp);
        fclose(fp);
    } else {
        initRoutes();
    }
}

void saveData() {
    FILE *fp = fopen("bus_data.dat", "wb");
    if(fp) {
        fwrite(routes, sizeof(Route), MAX_ROUTES, fp);
        fwrite(&ticketCount, sizeof(int), 1, fp);
        fwrite(&nextTicketId, sizeof(int), 1, fp);
        fwrite(tickets, sizeof(Ticket), ticketCount, fp);
        fclose(fp);
    }
}

void displayRoutes() {
    printf("\n--- Available Routes ---\n");
    for(int i = 0; i < MAX_ROUTES; i++) {
        int available = 0;
        for(int j = 0; j < CAPACITY; j++) {
            if(routes[i].seats[j] == 0) available++;
        }
        printf("Route ID: %d | %s to %s | Fare: $%.2f | Capacity: %d | Available: %d\n", 
               routes[i].id, routes[i].origin, routes[i].dest, routes[i].fare, CAPACITY, available);
    }
}

void bookTicket() {
    if (ticketCount >= MAX_TICKETS) {
        printf("Error: System limit reached, cannot book more tickets.\n");
        return;
    }

    displayRoutes();
    int rId;
    printf("\nEnter Route ID to book: ");
    scanf("%d", &rId);

    int routeIndex = -1;
    for(int i = 0; i < MAX_ROUTES; i++) {
        if(routes[i].id == rId) {
            routeIndex = i;
            break;
        }
    }

    if(routeIndex == -1) {
        printf("Invalid Route ID!\n");
        return;
    }

    printf("Available Seats: ");
    int available = 0;
    for(int j = 0; j < CAPACITY; j++) {
        if(routes[routeIndex].seats[j] == 0) {
            printf("%d ", j + 1);
            available++;
        }
    }
    printf("\n");

    if(available == 0) {
        printf("Sorry, no seats available on this route.\n");
        return;
    }

    int seatNo;
    printf("Enter Seat Number to book: ");
    scanf("%d", &seatNo);

    if(seatNo < 1 || seatNo > CAPACITY) {
        printf("Invalid seat number! Must be between 1 and %d.\n", CAPACITY);
        return;
    }

    if(routes[routeIndex].seats[seatNo - 1] == 1) {
        printf("Seat %d is already booked.\n", seatNo);
        return;
    }

    printf("Enter Passenger Name (without spaces): ");
    char pName[50];
    scanf("%49s", pName);

    // Book the seat
    routes[routeIndex].seats[seatNo - 1] = 1;

    // Create ticket
    Ticket newTicket;
    newTicket.ticketId = nextTicketId++;
    strcpy(newTicket.name, pName);
    newTicket.routeId = rId;
    newTicket.seatNumber = seatNo;
    newTicket.status = 1;

    tickets[ticketCount++] = newTicket;
    
    saveData(); // Save state

    printf("\n*** Booking Successful! ***\n");
    printf("Ticket ID: %d\n", newTicket.ticketId);
    printf("Passenger: %s\n", newTicket.name);
    printf("Route: %s to %s\n", routes[routeIndex].origin, routes[routeIndex].dest);
    printf("Seat Number: %d\n", seatNo);
    printf("Fare: $%.2f\n", routes[routeIndex].fare);
}

void cancelTicket() {
    int tId;
    printf("\nEnter Ticket ID to cancel: ");
    scanf("%d", &tId);

    for(int i = 0; i < ticketCount; i++) {
        if(tickets[i].ticketId == tId) {
            if(tickets[i].status == 0) {
                printf("Ticket %d is already cancelled.\n", tId);
                return;
            }

            // Find route and free seat
            int routeIndex = -1;
            for(int r = 0; r < MAX_ROUTES; r++) {
                if(routes[r].id == tickets[i].routeId) {
                    routeIndex = r;
                    break;
                }
            }

            if(routeIndex != -1) {
                routes[routeIndex].seats[tickets[i].seatNumber - 1] = 0; // Free the seat
            }

            tickets[i].status = 0; // Mark as cancelled
            saveData();
            printf("Ticket ID %d has been successfully cancelled. Seat %d is now free.\n", tId, tickets[i].seatNumber);
            return;
        }
    }
    printf("Ticket ID %d not found!\n", tId);
}

void searchTicket() {
    int tId;
    printf("\nEnter Ticket ID to search: ");
    scanf("%d", &tId);

    for(int i = 0; i < ticketCount; i++) {
        if(tickets[i].ticketId == tId) {
            printf("\n--- Ticket Details ---\n");
            printf("Ticket ID: %d\n", tickets[i].ticketId);
            printf("Passenger: %s\n", tickets[i].name);
            
            // Find route details
            for(int r = 0; r < MAX_ROUTES; r++) {
                if(routes[r].id == tickets[i].routeId) {
                    printf("Route: %s to %s\n", routes[r].origin, routes[r].dest);
                    printf("Fare: $%.2f\n", routes[r].fare);
                    break;
                }
            }
            
            printf("Seat Number: %d\n", tickets[i].seatNumber);
            printf("Status: %s\n", tickets[i].status == 1 ? "Active" : "Cancelled");
            return;
        }
    }
    printf("Ticket ID %d not found!\n", tId);
}

void dailyReport() {
    printf("\n--- Daily Collection Report ---\n");
    float totalRevenue = 0;
    int totalTickets = 0;

    for(int r = 0; r < MAX_ROUTES; r++) {
        int rTickets = 0;
        float rRevenue = 0;

        for(int t = 0; t < ticketCount; t++) {
            if(tickets[t].routeId == routes[r].id && tickets[t].status == 1) {
                rTickets++;
                rRevenue += routes[r].fare;
            }
        }

        printf("Route ID %d (%s to %s):\n", routes[r].id, routes[r].origin, routes[r].dest);
        printf("  Tickets Booked: %d\n", rTickets);
        printf("  Revenue: $%.2f\n", rRevenue);
        
        totalTickets += rTickets;
        totalRevenue += rRevenue;
    }

    printf("-----------------------------------------\n");
    printf("Total Tickets Booked Today: %d\n", totalTickets);
    printf("Total Revenue Today: $%.2f\n", totalRevenue);
}
