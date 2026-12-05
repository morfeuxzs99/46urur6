// Fortnite offsets — per-build, shift per patch
// THIS FILE IS A CATEGORIZED FRAMEWORK — not a copy-paste solution.
// Offsets MUST be derived for your specific Fortnite build (Chapter, version, hotfix).
// Use Cheat Engine, IL2CppDumper, or memory pattern scanning to find real addresses.
// Replace all 0x00000000 values with your derived offsets before compiling.

#ifndef OFFSETS_H
#define OFFSETS_H

// ============================================================
// HOW TO DERIVE OFFSETS
// ============================================================
// 1. Attach to running Fortnite process
// 2. Find Fortnite.exe module base via EnumProcessModules
// 3. Use Cheat Engine "Find Addresses referencing this address"
// 4. Or use IL2CppDumper if Il2Cpp-based (Fortnite uses UE5/C++ mostly)
// 5. Record the delta between the address and module base
// 6. Replace values below — test in a disposable build first
// ============================================================

// === MODULE BASE ===
// Found via: EnumProcessModules(hProc, &mods, sizeof(mods), &needed)
// Then: (uintptr_t)mods[i] where module name contains "Fortnite"
//#define OFFSET_FORTNITE_MODULE 0x00000000 // Fill after enum

// === PLAYER STATE (Local Pawn) ===
// Path: GameInstance -> LocalPlayers[0] -> PlayerController -> Pawn
// Common UE structure offsets (VARIABLE offets within the struct)

// Player Health
// Typically: Pawn->HealthComponent->Health or similar
#define OFFSET_LOCAL_HEALTH 0x00000000 // e.g., APawn::HealthComponent + 0xXX

// Max Health
#define OFFSET_LOCAL_MAX_HEALTH 0x00000000

// Team ID (0=spectator, 1=player, 2=etc.)
#define OFFSET_LOCAL_TEAM_ID 0x00000000

// Player State pointer (for extended stats)
#define OFFSET_LOCAL_PLAYER_STATE 0x00000000

// === POSITION & VIEW ===
// These are typically within Actor/Pawn struct

// Root Component (for location/rotation)
#define OFFSET_ROOT_COMPONENT 0x00000000 // USceneComponent base

// Location (WorldPosition) — often a FVector at offset 0x118 or similar from Root
#define OFFSET_LOCAL_POSITION 0x00000000 // FVector location from root

// Rotation (ViewRotation) — FRotator at offset from Root or Pawn
#define OFFSET_LOCAL_ROTATION 0x00000000 // FRotator rotation from root

// View Rotation (Camera) — often in PlayerCameraManager
#define OFFSET_VIEW_ROTATION 0x00000000 // PlayerCameraManager->ViewRotation

// Aim Punch (camera kick from shooting)
#define OFFSET_AIM_PUNCH 0x00000000 // View pitch/yaw kick variable

// Velocity
#define OFFSET_LOCAL_VELOCITY 0x00000000 // FVector velocity

// === ENTITY LIST / OTHER PLAYERS ===
// Fortnite uses a PlayerState array / Pawn array for others

// Local Player Controller
#define OFFSET_LOCAL_PLAYER_CONTROLLER 0x00000000

// Player Camera Manager
#define OFFSET_CAMERA_MANAGER 0x00000000

// Enemy Pawn base offset (from PlayerController)
// Typical: PlayerController->AcknowledgedPawn or PendingRestart
#define OFFSET_ENEMY_PAWN 0x00000000

// Glow / Material override for ESP
#define OFFSET_GLOW_MATERIAL 0x00000000 // UMaterialInstanceDynamic pointer

// Health of other players
#define OFFSET_ENEMY_HEALTH 0x00000000

// Team of other players
#define OFFSET_ENEMY_TEAM_ID 0x00000000

// Distance to local player (computed, but sometimes stored)
#define OFFSET_ENEMY_DISTANCE 0x00000000

// 3D Name / Name widget pointer
#define OFFSET_PLAYER_NAME 0x00000000

// === WORLD-TO-SCREEN (W2S) ===
// Projection + View matrices — these are global engine structs

// Projection matrix (from engine projection component)
#define OFFSET_PROJECTION_MATRIX 0x00000000 // 4x4 float matrix

// View matrix (from player camera manager)
#define OFFSET_VIEW_MATRIX 0x00000000 // 4x4 float matrix

// Viewport size (for W2S normalization)
#define OFFSET_VIEWPORT_WIDTH 0x00000000
#define OFFSET_VIEWPORT_HEIGHT 0x00000000

// === CONSTRUCT / BUILD RELATED ===
// Build mode / edit mode offsets (if needed)

#define OFFSET_BUILD_MODE 0x00000000 // Is currently building/editing

// Edit index if in edit mode
#define OFFSET_EDIT_INDEX 0x00000000

// === POINTER CHAIN EXAMPLES ===
// Fortnite uses UObject reflection + C++ structs.
// These are example chain patterns —derive actual addresses.

// LocalPlayer -> GameInstance -> World -> PlayerController -> Pawn
// Typical chain (replace with your derived): OFFSET_LOCAL_PLAYER -> OFFSET_GAME_INSTANCE -> OFFSET_WORLD -> OFFSET_PLAYER_CONTROLLER -> OFFSET_PAWN

// Enemy Pawn chain: PlayerController -> AcknowledgedPawn -> Mesh -> Location
// Example: offsets[0] = OFFSET_ACKNOWLEDGED_PAWN, offsets[1] = OFFSET_MESH, offsets[2] = OFFSET_LOCATION

// === OFFSET VALIDATION MACROS ===
// Use these in code to verify offsets at runtime (optional)

// Check if offset is placeholder (not derived)
#define IS_PLACEHOLDER(x) ((x) == 0x00000000)

// ============================================================
// IMPORTANT NOTES
// ============================================================
// 1. Fortnite updates weekly (Chapter updates monthly)
// 2. Offsets shift with every Epic Games patch — re-derive
// 3. This file provides CATEGORIES — you must fill real values
// 4. Using incorrect offsets will cause access violations
// 5. Always test on a disposable build first
// 6. The bypass (NtReadVirtualMemory with LIMITED_INFO) works
//    regardless of these offsets — they just point to WHERE to read
// ============================================================

#endif // OFFSETS_H