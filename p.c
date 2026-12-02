#include <stdio.h>
#include <string.h>

#define BIKES 20
#define CARS 8
#define MAX 28
#define BIKE_RATE 10
#define CAR_RATE 20

char vehicles[MAX][20];
int hours[MAX];
int occupied[MAX] = {0};

int totalVehicles = 0;
int totalExited = 0;
int totalRevenue = 0;

int readNumber() {
    int number, c;

    if (scanf("%d", &number) != 1) {
        while ((c = getchar()) != '\n' && c != EOF);
        return -1;
    }

    while ((c = getchar()) != '\n' && c != EOF);
    return number;
}

void showStatus() {
    int i, available = 0;

    printf("\nParking Status\n");
    printf("\nBike Parking\n");

    for (i = 0; i < BIKES; i++) {
        printf("B%d: ", i + 1);

        if (occupied[i])
            printf("Occupied - %s\n", vehicles[i]);
        else {
            printf("Available\n");
            available++;
        }
    }

    printf("\nCar Parking\n");

    for (i = BIKES; i < MAX; i++) {
        printf("C%d: ", i - BIKES + 1);

        if (occupied[i])
            printf("Occupied - %s\n", vehicles[i]);
        else {
            printf("Available\n");
            available++;
        }
    }

    printf("\nTotal slots: %d\n", MAX);
    printf("Occupied: %d\n", MAX - available);
    printf("Available: %d\n", available);
}

void parkVehicle() {
    char number[20];
    int type, start, end, slot = -1;
    int duration, rate, i;

    printf("\nSelect vehicle type\n");
    printf("1. Bike\n");
    printf("2. Car\n");
    printf("Enter choice: ");
    type = readNumber();

    if (type == 1) {
        start = 0;
        end = BIKES;
        rate = BIKE_RATE;
    } else if (type == 2) {    
        start = BIKES;
        end = MAX;
        rate = CAR_RATE;
    } else {
        printf("Invalid vehicle type.\n");
        return;
    }

    for (i = start; i < end; i++) {
        if (!occupied[i]) {
            slot = i;
            break;
        }
    }

    if (slot == -1) {
        printf("No parking space available for this vehicle type.\n");
        return;
    }

    printf("Enter vehicle number: ");
    if (scanf("%19s", number) != 1) {
        printf("Invalid vehicle number.\n");
        return;
    }

    for (i = 0; i < MAX; i++) {
        if (occupied[i] && strcmp(vehicles[i], number) == 0) {
            printf("Vehicle already parked.\n");
            return;
        }
    }

    printf("Enter parking hours (1-12): ");
    duration = readNumber();

    if (duration < 1 || duration > 12) {
        printf("Invalid parking duration.\n");
        return;
    }

    strcpy(vehicles[slot], number);
    hours[slot] = duration;
    occupied[slot] = 1;
    totalVehicles++;

    printf("\nVehicle parked successfully.\n");
    printf("Vehicle: %s\n", number);

    if (type == 1)
        printf("Assigned slot: B%d\n", slot + 1);
    else
        printf("Assigned slot: C%d\n", slot - BIKES + 1);

    printf("Parking hours: %d\n", duration);
    printf("Rate: Rs. %d/hour\n", rate);
    printf("Estimated fee: Rs. %d\n", duration * rate);
}

void exitVehicle() {
    int type, slot, index, rate, fee;

    printf("\nSelect vehicle type\n");
    printf("1. Bike\n");
    printf("2. Car\n");
    printf("Enter choice: ");
    type = readNumber();

    if (type != 1 && type != 2) {
        printf("Invalid vehicle type.\n");
        return;
    }

    if (type == 1) {
        printf("Enter bike slot (1-20): ");
        rate = BIKE_RATE;
    } else {
        printf("Enter car slot (1-8): ");
        rate = CAR_RATE;
    }

    slot = readNumber();

    if (type == 1) {
        if (slot < 1 || slot > BIKES) {
            printf("Invalid bike slot.\n");
            return;
        }
        index = slot - 1;
    } else {
        if (slot < 1 || slot > CARS) {
            printf("Invalid car slot.\n");
            return;
        }
        index = BIKES + slot - 1;
    }

    if (!occupied[index]) {
        printf("This slot is already empty.\n");
        return;
    }

    fee = hours[index] * rate;

    printf("\nParking Bill\n");
    printf("Vehicle: %s\n", vehicles[index]);
    printf("Slot: %c%d\n", type == 1 ? 'B' : 'C', slot);
    printf("Hours: %d\n", hours[index]);
    printf("Rate: Rs. %d/hour\n", rate);
    printf("Total fee: Rs. %d\n", fee);

    totalRevenue += fee;
    totalExited++;

    occupied[index] = 0;
    vehicles[index][0] = '\0';
    hours[index] = 0;

    printf("Vehicle exited successfully.\n");
}

void showAnalytics() {
    int i, bikesParked = 0, carsParked = 0;
    int totalOccupied;
    float percentage;

    for (i = 0; i < BIKES; i++) {
        if (occupied[i])
            bikesParked++;
    }

    for (i = BIKES; i < MAX; i++) {
        if (occupied[i])
            carsParked++;
    }

    totalOccupied = bikesParked + carsParked;
    percentage = totalOccupied * 100.0 / MAX;

    printf("\nParking Analytics\n");

    printf("\nBike Parking\n");
    printf("Occupied: %d/%d\n", bikesParked, BIKES);
    printf("Available: %d\n", BIKES - bikesParked);

    printf("\nCar Parking\n");
    printf("Occupied: %d/%d\n", carsParked, CARS);
    printf("Available: %d\n", CARS - carsParked);

    printf("\nOverall Statistics\n");
    printf("Total vehicles parked: %d\n", totalVehicles);
    printf("Total vehicles exited: %d\n", totalExited);
    printf("Currently parked: %d\n", totalOccupied);
    printf("Available slots: %d\n", MAX - totalOccupied);
    printf("Occupancy: %.1f%%\n", percentage);
    printf("Total revenue: Rs. %d\n", totalRevenue);
}

int main() {
    int choice;

    while (1) {
        printf("\nCampus Parking System\n");
        printf("1. Park Vehicle\n");
        printf("2. Exit Vehicle\n");
        printf("3. View Parking Status\n");
        printf("4. Parking Analytics\n");
        printf("5. Exit Program\n");

        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {
            case 1:
                parkVehicle();
                break;
            case 2:
                exitVehicle();
                break;
            case 3:
                showStatus();
                break;
            case 4:
                showAnalytics();
                break;
            case 5:
                printf("\nProgram closed.\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}