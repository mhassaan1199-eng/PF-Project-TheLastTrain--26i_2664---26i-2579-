#include "level.h"
#include "util.h"

#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>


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

            return true;  // This symbol is an entity

        default:
            return false; // This symbol is not an entity
    }
}


void addRoomEntity(
    int floor,
    int room,
    char symbol,
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    // Check if floor is valid
    if (floor < 0 || floor >= NUM_FLOORS)
        return;

    // Check if room is valid
    if (room < 0 || room >= ROOMS_PER_FLOOR)
        return;

    if (entityCounts[floor][room] >= MAX_ENTITIES_PER_ROOM)
        return;

    roomEntities[floor][room][entityCounts[floor][room]] = symbol;

    entityCounts[floor][room]++;
}

bool loadBuildingMap(
    const char* filename,
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
  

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

    

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        FILE* file = fopen(filename, "r");

        
        if (file == nullptr)
            return false;

        char line[MAX_LINE_LEN];
        char entityLine[MAX_LINE_LEN];

        int floorNumber = f + 1;
        bool found = false;

        

        while (fgets(line, sizeof(line), file))
        {
            char label[20];

            sprintf(label, "F%d-R1", floorNumber);

            if (strstr(line, label) != nullptr)
            {
                found = true;
                break;
            }
        }
        
        if (!found)
        {
            fclose(file);
            return false;
        }


        // STEP D: Read the line containing entities

        if (!fgets(entityLine, sizeof(entityLine), file))
        {
            fclose(file);
            return false;
        }


        

        for (int r = 0; r < ROOMS_PER_FLOOR - 1; r++)
        {
            char label1[20];
            char label2[20];

            sprintf(label1, "F%d-R%d", floorNumber, r + 1);
            sprintf(label2, "F%d-R%d", floorNumber, r + 2);

            char* pos1 = strstr(line, label1);
            char* pos2 = strstr(line, label2);

            
            if (pos1 == nullptr || pos2 == nullptr)
                continue;

            
            char* p = pos1 + strlen(label1);

            while (p < pos2)
            {
                
                if (*p == 'D' || *p == 'W' || *p == '#')
                {
                    horizontalConn[f][r] = *p;
                    break;
                }

                
                if (*p == 'L')
                {
                    
                    if (!(p + 1 < pos2 && (p[1] == '1' || p[1] == '2')))
                    {
                        horizontalConn[f][r] = CONN_LOCKED_DOOR;
                        break;
                    }
                }

                p++;
            }
        }

        int labelCol[ROOMS_PER_FLOOR];

        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            char label[20];
            sprintf(label, "F%d-R%d", floorNumber, r + 1);

            char* pos = strstr(line, label);

            if (pos == nullptr)
            {
                fclose(file);
                return false;
            }

            labelCol[r] = (int)(pos - line);
        }

        int rightWall = labelCol[ROOMS_PER_FLOOR - 1] + 12;

        for (int i = labelCol[ROOMS_PER_FLOOR - 1]; line[i] != '\0'; i++)
        {
            if (line[i] == '|')
            {
                rightWall = i;
                break;
            }
        }

        for (int i = 0; entityLine[i] != '\0'; i++)
        {
            char symbol = entityLine[i];

            if (!isEntitySymbol(symbol))
                continue;

            int room = -1;

            for (int r = 0; r < ROOMS_PER_FLOOR; r++)
            {
                int leftEdge = labelCol[r] - 2;
                int rightEdge = (r + 1 < ROOMS_PER_FLOOR) ? labelCol[r + 1] - 2 : rightWall;

                if (i > leftEdge && i < rightEdge)
                {
                    room = r;
                    break;
                }
            }

            if (room != -1)
            {
                addRoomEntity(f, room, symbol, roomEntities, entityCounts);
            }
        }

        fclose(file);
    }

    return true;
}


bool loadInitialState(
    const char* filename,
    int& playerFloor,
    int& playerRoom,
    int& energy,
    int& time,
    int& score,
    char inventory[MAX_INVENTORY_CAPACITY],
    int& inventoryCount,
    bool objectives[NUM_OBJECTIVES],
    int& emergencyTripsLeft)
{
    FILE* file = fopen(filename, "r");

    // Check if the file opened successfully
    if (file == nullptr)
        return false;


    // STEP A: Set default values

    playerFloor = 1;
    playerRoom = 1;

    energy = INITIAL_ENERGY;
    time = INITIAL_TIME;
    score = INITIAL_SCORE;

    inventoryCount = 0;
    emergencyTripsLeft = 0;


    for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++)
    {
        inventory[i] = ENT_NONE;
    }

    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        objectives[i] = false;
    }



    char line[MAX_LINE_LEN];
    bool playerSelects = false;

    while (fgets(line, sizeof(line), file))
    {
        if (strstr(line, "START_ROOM: PLAYER_SELECTS") != nullptr)
        {
            playerSelects = true;
        }

        if (strstr(line, "INITIAL_ENERGY:") != nullptr)
        {
            energy = atoi(strchr(line, ':') + 1);
        }

        if (strstr(line, "INITIAL_TIME:") != nullptr)
        {
            time = atoi(strchr(line, ':') + 1);
        }
        if (strstr(line, "INITIAL_SCORE:") != nullptr)
        {
            score = atoi(strchr(line, ':') + 1);
        }
    }

    fclose(file);


    if (playerSelects)
    {
        std::cout << "\n========== SELECT STARTING ROOM ==========\n";

        bool valid = false;

        while (!valid)
        {
            std::cout << "Enter floor number (1-" << NUM_FLOORS << "): ";
            if (!(std::cin >> playerFloor))
            {
                if (std::cin.eof()) return false;
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                playerFloor = 0;
            }

            std::cout << "Enter room number (1-" << ROOMS_PER_FLOOR << "): ";
            if (!(std::cin >> playerRoom))
            {
                if (std::cin.eof()) return false;
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                playerRoom = 0;
            }

            valid = validateStartingRoom(playerFloor, playerRoom, nullptr);

            if (!valid)
            {
                std::cout << "Invalid room. Please try again.\n";
            }
        }
    }

    return true;
}


bool validateStartingRoom(
    int startFloor,
    int startRoom,
    const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
{
    (void)horizontalConn;

    // Check floor number
    if (startFloor < 1 || startFloor > NUM_FLOORS)
        return false;

    
    if (startRoom < 1 || startRoom > ROOMS_PER_FLOOR)
        return false;

    return true;
}


const char* getEntityName(char entitySymbol)
{
    switch (entitySymbol)
    {
        case ENT_MASTER_KEY:          return "Master Key";
        case ENT_ENERGY_PACK:         return "Energy Pack";
        case ENT_EMERGENCY_TOOLKIT:   return "Emergency Toolkit";
        case ENT_CLUE_4:              return "Clue Digit 4";
        case ENT_FUSE:                return "Fuse";
        case ENT_CAT:                 return "Stranded Cat";
        case ENT_CONTROL_PANEL:       return "Control Panel";
        case ENT_LIFT_PASS:           return "Lift Pass";
        case ENT_PASSENGER:           return "Passenger";
        case ENT_MEDICAL_KIT:         return "Medical Kit";
        case ENT_EMERGENCY_CARD:      return "Emergency Access Card";
        case ENT_CLUE_2:              return "Clue Digit 2";
        case ENT_CLUE_7:              return "Clue Digit 7";
        case ENT_CABINET_TRAIN_KEY:   return "Cabinet / Train Key";
        case ENT_CAT_CARRIER:         return "Cat Carrier";
        case ENT_OBSERVATION_TOKEN:   return "Observation Token";

        default:
            return "Unknown Entity";
    }
}
