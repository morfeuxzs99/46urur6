// Aimbot base skeleton for Fortnite
// Language: C++ // Target: Windows 11, MSVC
// Integrates with the trainer attach pattern — reads player/aim data through
// handle-hygiene NtReadVirtualMemory (no VM_RIGHTS needed on the handle)
#include <windows.h>
#include <winternl.h>
#include <cmath>
#include <vector>

using NtReadFn = NTSTATUS(NTAPI*)(HANDLE, PVOID, PVOID, SIZE_T, PSIZE_T);

struct Vec3 { float x, y, z; };

// Angle difference — normalizes to [-180, 180]
float delta_ang(float target, float current) {
    float d = target - current;
    while (d > 180.0f) d -= 360.0f;
    while (d < -180.0f) d += 360.0f;
    return d;
}

// Aim at target position — returns pitch/yaw offsets
void calculate_aim(const Vec3& local_pos, const Vec3& aim_pos, float local_pitch, float local_yaw, float& out_pitch, float& out_yaw) {
    // Vector from local to target
    float dx = aim_pos.x - local_pos.x;
    float dy = aim_pos.y - local_pos.y; // y is up in some coords, depth in others
    float dz = aim_pos.z - local_pos.z;
    
    // Distance in 2D screen-projected space roughly
    float dist = std::sqrt(dx*dx + dy*dy + dz*dz);
    
    // Pitch: up/down angle (negated because screen y-down)
    out_pitch = -std::asin(dz / dist) * 57.295779513082f; // radians to degrees
    
    // Yaw: left/right angle
    out_yaw = std::atan2(dx, dz) * 57.295779513082f;
    
    // Normalize
    out_pitch = delta_ang(out_pitch, local_pitch);
    out_yaw = delta_ang(out_yaw, local_yaw);
}

// Read a Vec3 from memory address
bool read_vec3(HANDLE proc, uintptr_t addr, Vec3& out) {
    SIZE_T n; return (NtReadFn)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtReadVirtualMemory")(proc, (PVOID)addr, &out, sizeof(Vec3), &n) >= 0;
}

int main() {
    // Skeleton — integrate with fortnite_trainer.cpp attach loop
    // Steps:
    // 1. After attach(), get local player pawn base address
    // 2. Read local pawn position: Vec3 local_pos; read_vec3(g_proc, local_pawn + OFFSET_POS, local_pos)
    // 3. Read enemy pawn position similarly
    // 4. calculate_aim(local_pos, enemy_pos, local_pitch, local_yaw, out_pitch, out_yaw)
    // 5. Apply aim correction (write to memory or send to input)
    // 6. Smooth / angle clamp to avoid detection
    
    return 0;
}