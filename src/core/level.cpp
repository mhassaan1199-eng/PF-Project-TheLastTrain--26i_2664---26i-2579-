#include "include/level.h"
#include "include/util.h"

#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

// Helper function: check if a character is a valid room entity symbol
bool isEntitySymbol(char symbol)
{
    switch (symbol)
    {
        case ENT_MASTER_KEY:
        case ENT_ENERGY_PACK:
        case ENT_EMERGENCY_TOOLKIT:
        case ENT_CLUE_4:
        case ENT_FUSE:
        case ENT_CAT:
        case ENT_CONTROL_PANEL:
        case ENT_LIFT_PASS:
        case ENT_PASSENGER:
        case ENT_MEDICAL_KIT:
        case ENT_EMERGENCY_CARD:
        case ENT_CLUE_2:
        case ENT_CLUE_7:
        case ENT_CABINET_TRAIN_KEY:
        case ENT_CAT_CARRIER:
        case ENT_OBSERVATION_TOKEN:
            return true;

        default:
            return false;
    }
}

// Helper function: add an entity to a room if there is space
void addRoomEntity(
    int floor,
    int room,
    char symbol,
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    if (floor < 0 || floor >= NUM_FLOORS)
        return;

    if (room < 0 || room >= ROOMS_PER_FLOOR)
        return;

    if (entityCounts[floor][room] >= MAX_ENTITIES_PER_ROOM)
        return;

    int idx = entityCounts[floor][room];
    roomEntities[floor][room][idx] = symbol;
    entityCounts[floor][room]++;
}

// Load building map from text file
bool loadBuildingMap(
    const char* filename,
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    // Step 1: Open the building file
    FILE* file = fopen(filename, "r");

    if (file == NULL)
    {
        cout << "Error: Unable to open building map file: "
             << filename << endl;
        return false;
    }

    // Step 2: Initialize connections, entity counts, and entity slots
    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR - 1; r++)
        {
            horizontalConn[f][r] = CONN_NONE;
        }

        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            entityCounts[f][r] = 0;

            for (int e = 0; e < MAX_ENTITIES_PER_ROOM; e++)
            {
                roomEntities[f][r][e] = ENT_NONE;
            }
        }
    }

    // Step 3: Read the building file line by line
    char line[MAX_LINE_LEN];
    char entityLine[MAX_LINE_LEN];

    while (fgets(line, MAX_LINE_LEN, file) != NULL)
    {
        // Check if this line starts a floor (contains "F<floor>-R1")
        for (int f = 0; f < NUM_FLOORS; f++)
        {
            int floorNum = f + 1;
            char firstRoomLabel[16];
            sprintf(firstRoomLabel, "F%d-R1", floorNum);

            if (strstr(line, firstRoomLabel) != NULL)
            {
                // Read the next line which holds room entities
                if (fgets(entityLine, MAX_LINE_LEN, file) == NULL)
                {
                    fclose(file);
                    return false;
                }

                // Find column index of each room label (F<floor>-R1 .. F<floor>-R4)
                int labelCol[ROOMS_PER_FLOOR];
                int labelLen[ROOMS_PER_FLOOR];
                bool allRoomsFound = true;

                for (int r = 0; r < ROOMS_PER_FLOOR; r++)
                {
                    char roomLabel[16];
                    sprintf(roomLabel, "F%d-R%d", floorNum, r + 1);

                    char* foundPos = strstr(line, roomLabel);
                    if (foundPos == NULL)
                    {
                        allRoomsFound = false;
                        break;
                    }

                    labelCol[r] = (int)(foundPos - line);
                    labelLen[r] = (int)strlen(roomLabel);
                }

                if (!allRoomsFound)
                {
                    fclose(file);
                    return false;
                }

                // Check horizontal connections between adjacent rooms
                for (int r = 0; r < ROOMS_PER_FLOOR - 1; r++)
                {
                    int startIdx = labelCol[r] + labelLen[r];
                    int endIdx = labelCol[r + 1];

                    for (int i = startIdx; i < endIdx; i++)
                    {
                        if (line[i] == CONN_DOOR ||
                            line[i] == CONN_WINDOW ||
                            line[i] == CONN_BLOCKED)
                        {
                            horizontalConn[f][r] = line[i];
                            break;
                        }

                        // 'L' is a locked door unless followed by '1' or '2' (lift labels L1/L2)
                        if (line[i] == 'L')
                        {
                            if (!(i + 1 < endIdx && (line[i + 1] == '1' || line[i + 1] == '2')))
                            {
                                horizontalConn[f][r] = CONN_LOCKED_DOOR;
                                break;
                            }
                        }
                    }
                }

                // Find right wall of the last room
                int rightWall = labelCol[ROOMS_PER_FLOOR - 1] + 12;
                for (int i = labelCol[ROOMS_PER_FLOOR - 1]; line[i] != '\0'; i++)
                {
                    if (line[i] == '|')
                    {
                        rightWall = i;
                        break;
                    }
                }

                // Place entities from entityLine into their matching room column range
                for (int i = 0; entityLine[i] != '\0'; i++)
                {
                    char symbol = entityLine[i];

                    if (!isEntitySymbol(symbol))
                        continue;

                    for (int r = 0; r < ROOMS_PER_FLOOR; r++)
                    {
                        int leftEdge = labelCol[r] - 2;
                        int rightEdge = (r + 1 < ROOMS_PER_FLOOR)
                                        ? (labelCol[r + 1] - 2)
                                        : rightWall;

                        if (i > leftEdge && i < rightEdge)
                        {
                            addRoomEntity(f, r, symbol, roomEntities, entityCounts);
                            break;
                        }
                    }
                }
            }
        }
    }

    // Step 4: Close the file
    fclose(file);

    return true;
}

// Main function
int main()
{
    // Declare arrays to store building information
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1];
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR];

    // Load building information
    bool result = loadBuildingMap(
        "data/building.txt",
        horizontalConn,
        roomEntities,
        entityCounts
    );

    if (result == false)
    {
        cout << "Building map could not be loaded." << endl;
        return 1;
    }

    cout << "\nBuilding map file read successfully!" << endl;

    // Print summary of loaded connections and entities
    for (int f = 0; f < NUM_FLOORS; f++)
    {
        cout << "\n--- Floor " << (f + 1) << " ---" << endl;

        for (int r = 0; r < ROOMS_PER_FLOOR - 1; r++)
        {
            cout << "Conn R" << (r + 1) << "-R" << (r + 2)
                 << ": " << horizontalConn[f][r] << endl;
        }

        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            cout << "Room " << (r + 1) << " (" << entityCounts[f][r] << " entities): ";
            for (int e = 0; e < entityCounts[f][r]; e++)
            {
                cout << roomEntities[f][r][e] << " ";
            }
            cout << endl;
        }
    }

    return 0;
}
