#include "viewer_iface.h"
#include "level.h"
#include "util.h"
#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft)
{
    printHeader("GAME STATUS");
    cout << "Location: F" << playerFloor << "-R" << playerRoom << "\n";
    cout << "Energy: " << energy << " | Time: " << time << " | Score: " << score << "\n";
    cout << "Inventory: ";
    if (inventoryCount == 0)
        cout << "Empty";
    for (int i = 0; i < inventoryCount; i++)
        cout << inventory[i] << " (" << getEntityName(inventory[i]) << ")  ";
    cout << "\nEmergency lift trips: " << emergencyTripsLeft << "\n";
}

void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount)
{
    cout << "Room F" << floor << "-R" << room << " contains: ";
    if (entityCount == 0)
        cout << "nothing";
    for (int i = 0; i < entityCount; i++)
        cout << roomEntities[floor - 1][room - 1][i] << " ";
    cout << "\n";
}

void renderAsciiBuilding(int playerFloor, int playerRoom)
{
    printHeader("BUILDING MAP");
    for (int f = NUM_FLOORS; f >= 1; f--)
    {
        cout << "Floor " << f << "  ";
        for (int r = 1; r <= ROOMS_PER_FLOOR; r++)
        {
            if (f == playerFloor && r == playerRoom)
                cout << "[ YOU ]";
            else
                cout << "[F" << f << "-R" << r << "]";
            cout << " ";
        }
        cout << "\n";
    }
    cout << "\nStairs: R1 (F1-F2, F2-F3, F4-F5) | Lift 1: R3 (F1-F2) | Lift 2: F2, F4, F5\n";
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
    printHeader("OBJECTIVES");
    cout << (objectives[OBJ_MASTER_KEY]        ? "[X] " : "[ ] ") << "Collect Master Key\n";
    cout << (objectives[OBJ_CLUE_4]            ? "[X] " : "[ ] ") << "Find Clue 4\n";
    cout << (objectives[OBJ_CLUE_2]            ? "[X] " : "[ ] ") << "Find Clue 2\n";
    cout << (objectives[OBJ_CLUE_7]            ? "[X] " : "[ ] ") << "Find Clue 7\n";
    cout << (objectives[OBJ_CABINET_UNLOCKED]  ? "[X] " : "[ ] ") << "Unlock Cabinet (get Train Key)\n";
    cout << (objectives[OBJ_FUSE_INSTALLED]    ? "[X] " : "[ ] ") << "Install Fuse in Control Panel\n";
    cout << (objectives[OBJ_LIFT_PASS]         ? "[X] " : "[ ] ") << "Collect Lift Pass\n";
    cout << (objectives[OBJ_PASSENGER_RESCUED] ? "[X] " : "[ ] ") << "Rescue Passenger\n";
    cout << (objectives[OBJ_CAT_SECURED]       ? "[X] " : "[ ] ") << "Secure Cat\n";
    cout << (objectives[OBJ_TRAIN_PREPARED]    ? "[X] " : "[ ] ") << "Prepare Train at F5-R2\n";
}

void renderBuildingFile(const char* filename)
{
    FILE* file = fopen(filename, "r");
    if (file == NULL)
    {
        cout << "(Could not open " << filename << " to show the building.)\n";
        return;
    }

    printHeader("BUILDING ARCHITECTURE");

    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), file))
    {
        int len = (int)strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
        {
            line[len - 1] = '\0';
            len--;
        }
        cout << line << "\n";
    }

    fclose(file);
    cout << "\n";
}
