#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100
#define FILE_NAME "data/runners.txt"

typedef struct {
    int id;
    char name[50];
    int age;
    int runType;
    int totalSeconds;
} Runner;

/* Function prototypes */
int readInt(const char *message, int min, int max);
double getDistance(int type);
void addRunner(Runner runners[], int *count);
void displayRunners(Runner runners[], int count);
int searchRunner(Runner runners[], int count, int id);
void filterAge(Runner runners[], int count);
void sortRunners(Runner runners[], int count);
void calculatePace(Runner runners[], int count);
void printRunner(Runner r);
void saveData(Runner runners[], int count);
void loadData(Runner runners[], int *count);
void showMenu(void);

/* Main function */
int main(void) {
    Runner runners[MAX];
    int count = 0, choice, index, id;

    loadData(runners, &count);

    do {
        showMenu();
        choice = readInt("Enter choice: ", 0, 6);

        switch (choice) {
            case 1: addRunner(runners, &count); break;
            case 2: displayRunners(runners, count); break;
            case 3:
                id = readInt("Runner ID: ", 1, 999999);
                index = searchRunner(runners, count, id);
                if (index == -1)
                    printf("Runner not found!\n");
                else
                    printRunner(runners[index]);
                break;
            case 4: filterAge(runners, count); break;
            case 5: sortRunners(runners, count); break;
            case 6: calculatePace(runners, count); break;
            case 0: saveData(runners, count); break;
        }
    } while (choice != 0);

    return 0;
}

/* Display menu */
void showMenu(void) {
    printf("\n=== MARATHON RACE MANAGEMENT ===\n");
    printf("1. Register runner\n");
    printf("2. Display all runners\n");
    printf("3. Search runner by ID\n");
    printf("4. Filter runners by age\n");
    printf("5. Sort race results\n");
    printf("6. Calculate pace and split time\n");
    printf("0. Save and exit\n");
}

/* Input validation */
int readInt(const char *message, int min, int max) {
    char input[100];
    char extra;
    int value;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
            exit(0);

        if (strchr(input, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Invalid input!\n");
            continue;
        }

        if (sscanf(input, "%d %c", &value, &extra) == 1
            && value >= min && value <= max) {
            return value;
        }

        printf("Invalid input! Try again.\n");
    }
}

/* Running distance */
double getDistance(int type) {
    switch (type) {
        case 1: return 5.0;
        case 2: return 10.0;
        case 3: return 21.0975;
        case 4: return 42.195;
        default: return 0;
    }
}

/* Recursive search */
int searchRunner(Runner runners[], int count, int id) {
    if (count == 0)
        return -1;

    if (runners[count - 1].id == id)
        return count - 1;

    return searchRunner(runners, count - 1, id);
}

/* Register runner */
void addRunner(Runner runners[], int *count) {
    Runner r;
    char name[100];
    int hours, minutes, seconds;

    if (*count >= MAX) {
        printf("Registration is full!\n");
        return;
    }

    r.id = readInt("Runner ID: ", 1, 999999);

    if (searchRunner(runners, *count, r.id) != -1) {
        printf("Runner ID already exists!\n");
        return;
    }

    while (1) {
        printf("Runner name: ");

        if (fgets(name, sizeof(name), stdin) == NULL)
            return;

        if (strchr(name, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Name is too long!\n");
            continue;
        }

        name[strcspn(name, "\n")] = '\0';

        if (strlen(name) > 0 && strlen(name) < 50
            && strchr(name, '|') == NULL) {
            strcpy(r.name, name);
            break;
        }

        printf("Invalid name!\n");
    }

    r.age = readInt("Age: ", 1, 100);

    printf("1. 5 km\n");
    printf("2. 10 km\n");
    printf("3. Half Marathon\n");
    printf("4. Full Marathon\n");

    r.runType = readInt("Running type: ", 1, 4);

    do {
        hours = readInt("Hours: ", 0, 23);
        minutes = readInt("Minutes: ", 0, 59);
        seconds = readInt("Seconds: ", 0, 59);

        r.totalSeconds = hours * 3600
                       + minutes * 60
                       + seconds;

        if (r.totalSeconds == 0)
            printf("Time must be greater than zero!\n");

    } while (r.totalSeconds == 0);

    runners[*count] = r;
    (*count)++;

    printf("Runner registered successfully!\n");
}

/* Print one runner */
void printRunner(Runner r) {
    printf("%-8d %-20s %-5d %-10.4f %02d:%02d:%02d\n",
           r.id, r.name, r.age,
           getDistance(r.runType),
           r.totalSeconds / 3600,
           (r.totalSeconds % 3600) / 60,
           r.totalSeconds % 60);
}

/* Display all runners */
void displayRunners(Runner runners[], int count) {
    int i;

    if (count == 0) {
        printf("No runners registered!\n");
        return;
    }

    printf("\n%-8s %-20s %-5s %-10s %s\n",
           "ID", "Name", "Age", "Distance", "Time");

    for (i = 0; i < count; i++) {
        printRunner(runners[i]);
    }
}

/* Filter by age category */
void filterAge(Runner runners[], int count) {
    int category, min, max, i, found = 0;

    printf("1. Under 18\n");
    printf("2. Age 18-39\n");
    printf("3. Age 40-59\n");
    printf("4. Age 60+\n");

    category = readInt("Select category: ", 1, 4);

    switch (category) {
        case 1: min = 1; max = 17; break;
        case 2: min = 18; max = 39; break;
        case 3: min = 40; max = 59; break;
        default: min = 60; max = 100;
    }

    for (i = 0; i < count; i++) {
        if (runners[i].age >= min &&
            runners[i].age <= max) {
            printRunner(runners[i]);
            found++;
        }
    }

    if (found == 0)
        printf("No matching runners!\n");
}

/* Sort runners by race type and time */
void sortRunners(Runner runners[], int count) {
    int i, j, type, rank = 0;
    Runner temp;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {

            if (runners[j].runType > runners[j + 1].runType ||
                (runners[j].runType == runners[j + 1].runType &&
                 runners[j].totalSeconds >
                 runners[j + 1].totalSeconds)) {

                temp = runners[j];
                runners[j] = runners[j + 1];
                runners[j + 1] = temp;
            }
        }
    }

    printf("1. 5 km\n");
    printf("2. 10 km\n");
    printf("3. Half Marathon\n");
    printf("4. Full Marathon\n");

    type = readInt("Select race type: ", 1, 4);

    printf("\n=== FINAL RANKING ===\n");

    for (i = 0; i < count; i++) {
        if (runners[i].runType == type) {
            rank++;
            printf("%d. ", rank);
            printRunner(runners[i]);
        }
    }

    if (rank == 0)
        printf("No runners in this race!\n");
}

/* Calculate speed, pace and split time */
void calculatePace(Runner runners[], int count) {
    int id, index, km, split, totalSeconds;
    int paceSeconds;
    double distance, speed, pace;

    id = readInt("Runner ID: ", 1, 999999);
    index = searchRunner(runners, count, id);

    if (index == -1) {
        printf("Runner not found!\n");
        return;
    }

    distance = getDistance(runners[index].runType);
    totalSeconds = runners[index].totalSeconds;

    speed = distance * 3600 / totalSeconds;
    pace = totalSeconds / distance;
    paceSeconds = (int)(pace + 0.5);

    printf("\nRunner: %s\n", runners[index].name);
    printf("Average speed: %.2f km/h\n", speed);
    printf("Average pace: %d:%02d min/km\n",
           paceSeconds / 60, paceSeconds % 60);

    printf("\n%-12s %-12s\n", "Distance", "Time");

    for (km = 5; km <= distance; km += 5) {
        split = (int)(totalSeconds * km / distance + 0.5);

        printf("%-8d km %02d:%02d:%02d\n",
               km,
               split / 3600,
               (split % 3600) / 60,
               split % 60);
    }

    if (runners[index].runType >= 3) {
        printf("%.4f km %02d:%02d:%02d\n",
               distance,
               totalSeconds / 3600,
               (totalSeconds % 3600) / 60,
               totalSeconds % 60);
    }
}

/* Save data to file */
void saveData(Runner runners[], int count) {
    FILE *file = fopen(FILE_NAME, "w");
    int i;

    if (file == NULL) {
        printf("Error saving file!\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(file, "%d|%s|%d|%d|%d\n",
                runners[i].id,
                runners[i].name,
                runners[i].age,
                runners[i].runType,
                runners[i].totalSeconds);
    }

    fclose(file);
    printf("Data saved successfully!\n");
}

/* Load data from file */
void loadData(Runner runners[], int *count) {
    FILE *file = fopen(FILE_NAME, "r");
    Runner r;

    if (file == NULL) {
        printf("Starting with empty registration.\n");
        return;
    }

    while (*count < MAX &&
           fscanf(file, "%d|%49[^|]|%d|%d|%d",
                  &r.id, r.name, &r.age,
                  &r.runType, &r.totalSeconds) == 5) {

        if (r.id > 0 && r.age >= 1 && r.age <= 100 &&
            r.runType >= 1 && r.runType <= 4 &&
            r.totalSeconds > 0 && r.totalSeconds <= 86399 &&
            searchRunner(runners, *count, r.id) == -1) {

            runners[*count] = r;
            (*count)++;
        }
    }

    fclose(file);
    printf("%d runners loaded.\n", *count);
}
