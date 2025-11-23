#pragma once
#define SAFE_PUT_CHAR(row, col, ch)                          \
    do {                                                     \
        if ((row) < 0 || (row) >= SCREEN_ROW ||              \
            (col) < 0 || (col) >= SCREEN_COL) {              \
            __debugbreak();                                  \
            break; /* 또는 return, continue 등 상황에 맞게 */ \
        }                                                    \
        g_Screen[row][col] = (ch);                           \
    } while (0)

#define SAFE_SET_SKELD(row, col, value)                       \
    do {                                                      \
        if ((row) < 0 || (row) >= m_iRow ||                   \
            (col) < 0 || (col) >= m_iCol) {                   \
            __debugbreak();                                   \
        }                                                     \
        m_vSkeld[row][col] = (value);                         \
    } while (0)

const int MAP_ROWS = 28; 
const int MAP_COLS = 60; 

enum class GameResult {
    NONE, CREW_WIN, IMPOSTER_WIN
};

enum class ControlType {
    PLAYER = 0, CREW_AI, IMPOSTER_AI, GHOST
};

enum class RoleType {
    CREW = 0, IMPOSTER
};

enum class PlayerAction {
    NONE = 0, EMERGENCY, OPENCCTV, OPENADMIN, REPORT, KILL, SABOTAGE, MISSION
};

enum class CrewAIAction {
    NONE = 0,MOVE_TO_MISSION, DO_MISSION, REPORT, OPENCCTV, OPENADMIN
};

enum class ImposterAIAction {
    NONE = 0, CHASECREW, KILL, VENT, OPENCCTV, OPENADMIN, SABOTAGE, MISSION
};

enum class TileType {
	WALL = 0 , FLOOR, PLAYER, MISSION, EMERGENCY, CCTV, ADMIN
};

enum class RoomType {
	CAFETERIA = 0, WEAPONS, O2, NAVIGATION, SHIELDS, COMMUNICATION, STORAGE, ADMIN, ELETRIC_ROOM, 
	LOWERENGINE, UPPERENGINE,SECURITY, REACTOR, MEDBAY, HALLWAY
};

enum class SceneType {
	INGAME = 0, CREW_WIN, IMPOSTER_WIN, MAIN_MENU, LOBBY, EMERGENCY_MEETING, NONE
};

enum class DirectionType {
	UP = 0, DOWN, LEFT, RIGHT, NONE
};

enum class MissionType {
	NONE = 0,GENERIC, SABOTAGE, DOWNLOAD, UPLOAD, WIRE, FUEL, SCAN,
    LIGHT, REACTOR, O2, SABOTAGE_LIGHT, SABOTAGE_REACTOR_UP, SABOTAGE_REACTOR_DOWN, SABOTAGE_O2
};

enum class GameResultType {
	NONE, CREW_WIN, IMPOSTER_WIN
};

enum class eSabotageType
{
    NONE = 0, DOOR, LIGHT, REACTOR, O2, MAX
};

enum class eMissionCategory
{
    NORMAL, SABOTAGE
};

enum class eAIState
{
    IDLE = 0, MOVING_TO_MISSION, MOVING_TO_SABOTAGE_MISSION, DOING_MISSION, DEAD
};