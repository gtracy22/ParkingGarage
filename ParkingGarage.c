#include <stdio.h>
#include <string.h>

#define FLOORS 3
#define SPOTS_PER_FLOOR 5

/* I used a struct to track each garage spot's floor, spot number, occupancy, and license plate */
struct ParkingSpot {
    int floor;
    int spotNumber;
    int isOccupied;      // 0 = empty, 1 = occupied
    char plate[15];
};

/* I set every spot on every floor to empty at startup so there is no garbage data */
void initGarage(struct ParkingSpot garage[FLOORS][SPOTS_PER_FLOOR]) {
    for (int f = 0; f < FLOORS; f++) {
        for (int s = 0; s < SPOTS_PER_FLOOR; s++) {
            garage[f][s].floor = f + 1;
            garage[f][s].spotNumber = s + 1;
            garage[f][s].isOccupied = 0;
            strcpy(garage[f][s].plate, "NONE");
        }
    }
}

/* I print the garage floor by floor so I can see which spots are open or taken */
void viewGarage(struct ParkingSpot garage[FLOORS][SPOTS_PER_FLOOR]) {
    for (int f = 0; f < FLOORS; f++) {
        printf("\n--- Floor %d ---\n", f + 1);
        for (int s = 0; s < SPOTS_PER_FLOOR; s++) {
            if (garage[f][s].isOccupied) {
                printf("  Spot %d: [OCCUPIED] Plate: %s\n",
                       garage[f][s].spotNumber, garage[f][s].plate);
            } else {
                printf("  Spot %d: [EMPTY]\n", garage[f][s].spotNumber);
            }
        }
    }
}

/* I let the user pick their floor and spot number, validate the range, and check if it's already taken */
void parkCar(struct ParkingSpot garage[FLOORS][SPOTS_PER_FLOOR]) {
    int floor, spot;
    char plate[15];

    printf("Enter floor (1-%d): ", FLOORS);
    scanf("%d", &floor);
    printf("Enter spot number (1-%d): ", SPOTS_PER_FLOOR);
    scanf("%d", &spot);

    if (floor < 1 || floor > FLOORS || spot < 1 || spot > SPOTS_PER_FLOOR) {
        printf("Invalid floor or spot number.\n");
        return;
    }

    struct ParkingSpot *target = &garage[floor - 1][spot - 1];
    if (target->isOccupied) {
        printf("Sorry, Floor %d, Spot %d is already occupied by %s.\n",
               floor, spot, target->plate);
        return;
    }

    printf("Enter license plate: ");
    scanf("%14s", plate);

    target->isOccupied = 1;
    strcpy(target->plate, plate);
    printf("Car %s parked on Floor %d, Spot %d.\n", plate, floor, spot);
}

/* I subtract 1 from the floor and spot numbers to match the 2D array indices and free the space */
void leaveSpot(struct ParkingSpot garage[FLOORS][SPOTS_PER_FLOOR]) {
    int floor, spot;
    printf("Enter floor (1-%d): ", FLOORS);
    scanf("%d", &floor);
    printf("Enter spot number (1-%d): ", SPOTS_PER_FLOOR);
    scanf("%d", &spot);

    if (floor < 1 || floor > FLOORS || spot < 1 || spot > SPOTS_PER_FLOOR) {
        printf("Invalid floor or spot number.\n");
        return;
    }

    struct ParkingSpot *target = &garage[floor - 1][spot - 1];
    if (!target->isOccupied) {
        printf("Floor %d, Spot %d is already empty.\n", floor, spot);
    } else {
        printf("Car %s left Floor %d, Spot %d.\n", target->plate, floor, spot);
        target->isOccupied = 0;
        strcpy(target->plate, "NONE");
    }
}

/* main() creates the 2D garage array, initializes it, and runs the menu loop */
int main() {
    struct ParkingSpot garage[FLOORS][SPOTS_PER_FLOOR];
    int choice;

    initGarage(garage);

    do {
        printf("\n1. View Garage\n2. Park Car\n3. Car Leaves\n4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            viewGarage(garage);
        } else if (choice == 2) {
            parkCar(garage);
        } else if (choice == 3) {
            leaveSpot(garage);
        }
    } while (choice != 4);

    return 0;
}