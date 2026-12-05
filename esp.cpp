// ESP — World to Screen for Fortnite
// Language: C++ // Target: Windows 11, MSVC // Uses the handle-hygiene pattern from trainer.cpp
// W2S converts world coordinates to screen pixels — useful for ESP, aimbot targeting
#include <windows.h>
#include <winternl.h>
#include <cmath>

using NtReadFn = NTSTATUS(NTAPI*)(HANDLE, PVOID, PVOID, SIZE_T, PSIZE_T);

// Projection matrix row-major 4x4 (D3D style)
// | m00 m01 m02 m03 |
// | m10 m11 m12 m13 |
// | m20 m21 m22 m23 |
// | m30 m31 m32 m33 |
struct Matrix4x4 { float m[4][4]; };

// Convert world position to screen coordinates
// Returns true if visible on screen
bool w2s(const float* world_pos, const Matrix4x4& proj, const Matrix4x4& view, int& out_x, int& out_y, int screen_w, int screen_h) {
    // Transform by view matrix
    float x = world_pos[0] - view.m[3][0] * world_pos[2]; // simplified
    float y = world_pos[1] - view.m[3][1] * world_pos[2];
    float z = world_pos[2];
    
    // Transform by projection matrix
    float w = proj.m[3][0] * world_pos[0] + proj.m[3][1] * world_pos[1] + proj.m[3][2] * world_pos[2] + proj.m[3][3];
    
    if (std::abs(w) < 0.001f) return false;
    
    float invW = 1.0f / w;
    
    // Screen space
    out_x = (int)((screen_w / 2) + 0.5f * proj.m[0][0] * invW * screen_w + 0.5f);
    out_y = (int)((screen_h / 2) - 0.5f * proj.m[1][1] * invW * screen_h + 0.5f);
    
    // Check on-screen
    return out_x >= 0 && out_x < screen_w && out_y >= 0 && out_y < screen_h;
}

// Read view projection matrices from engine structs
// In practice you'd find these via UObject arrays or memory patterns
bool get_projection_matrix(HANDLE proc, Matrix4x4& out_proj) {
    // Placeholder — real implementation reads from Engine->GameViewport->ProjectionMatrix
    // or from the shader constant buffer
    memset(&out_proj, 0, sizeof(Matrix4x4));
    return false;
}

bool get_view_matrix(HANDLE proc, Matrix4x4& out_view) {
    // Placeholder — real implementation reads from PlayerCameraManager->ViewMatrix
    memset(&out_view, 0, sizeof(Matrix4x4));
    return false;
}

int main() {
    // This is a skeleton — integrate with your trainer attach loop
    // Once you have g_proc from the trainer, you can:
    // 1. Read player pawn location: float* pos = rd<float*>(base_addr + OFFSET_LOCATION)
    // 2. Get proj/view matrices
    // 3. Call w2s to get screen coords
    // 4. Draw overlay rectangles/text
    
    return 0;
}