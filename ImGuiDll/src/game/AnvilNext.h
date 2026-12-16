#pragma once
#include "scimitar.h"

namespace AnvilNext
{
	class CameraManager;

    class CameraManager
    {
    public:

        static auto get() -> AnvilNext::CameraManager*
        {
            unsigned __int64 v11_;
            __int64 v12_;
            unsigned __int64 v13;
            _QWORD v14_;
            __int64 v113_;

            auto qword_82794D8 = *( _QWORD* )(image + 0x82794D8);

            v11_ = retaddr >> 0x21;
            v113_ = ~( unsigned __int8 )(retaddr >> 0x21) & 3;

            if (v113_ != 0)
            {

                v12_ = (qword_82794D8 << 0x28) & 0xFF0000000000LL
                    | ( unsigned int )qword_82794D8 & 0xFF000000;
                v13 = (qword_82794D8 << 0x10) & 0xFF000000000000LL
                    | (( unsigned __int64 )qword_82794D8 >> 8) & 0xFF00000000LL
                    | HIDWORD(qword_82794D8) & 0xFF0000;
                v14_ = ( _QWORD )(v13
                    | BYTE2(qword_82794D8)
                    | (qword_82794D8 << 0x30) & 0xFF00000000000000uLL
                    | v12_
                    | HIWORD(qword_82794D8) & 0xFF00);
            }
            else
            {
                v13 = ( unsigned __int8 )((( unsigned int )v11_ ^ ( unsigned int )qword_82794D8) >> 0x10);
                v12_ = (qword_82794D8 << 0x10) & 0xFF000000000000LL;
                v14_ = ( _QWORD )(v11_
                    ^ (v13
                        | ((v11_ ^ qword_82794D8) << 0x28) & 0xFF0000000000LL
                        | ((v11_ ^ qword_82794D8) << 0x30) & 0xFF00000000000000uLL
                        | (( unsigned int )v11_ ^ ( unsigned int )qword_82794D8) & 0xFF000000
                        | (( unsigned __int64 )qword_82794D8 >> 8) & 0xFF00000000LL
                        | HIDWORD(qword_82794D8) & 0xFF0000
                        | v12_
                        | HIWORD(qword_82794D8) & 0xFF00));
            }

            if (!valid(v14_)) return nullptr;
            
            unsigned __int64 High;
            auto Value = 0x500BC79EE84EF8CALL - (retaddr >> 0x21);
            _umul128(0x5555555555555556ULL, Value, &High);
            auto v10 = ( signed __int64 )High;
            auto v11 = Value - 3 * v10;
            auto Encrypted = *( _QWORD* )(v14_ + 0x1DC0);

            if (Value == 3 * v10)
            {
                auto v14 = __ROL8__(Encrypted, 0x37) + 0x500BC79E2E194962LL;

                v13 = (v14 >> 8) & 0xFF000000
                    | (v14 << 0x10) & 0xFF00000000000000uLL
                    | (v14 >> 8) & 0xFF0000000000LL
                    | BYTE3(v14)
                    | (v14 << 0x20) & 0xFF000000000000LL
                    | (v14 << 0x18) & 0xFF00000000LL
                    | ( unsigned __int16 )(( _WORD )v14 << 8)
                    | (v14 >> 0x28) & 0xFF0000;
            }
            else if (v11 == 1)
            {
                auto v12 = __ROL8__(Encrypted, 0x37);

                v13 = ((v12 >> 8) & 0xFF000000
                    | (v12 << 0x10) & 0xFF00000000000000uLL
                    | (v12 >> 8) & 0xFF0000000000LL
                    | BYTE3(v12)
                    | (v12 << 0x20) & 0xFF000000000000LL
                    | (v12 << 0x18) & 0xFF00000000LL
                    | ( unsigned __int16 )(( _WORD )v12 << 8)
                    | (v12 >> 0x28) & 0xFF0000)
                    + 0x500BC79E2E194962LL;
            }
            else
            {
                auto v426 = Value - 3 * v10;

                auto EncryptedValue = Encrypted + 0x500BC79E2E194962LL;

                v13 = __ROL8__(
                    ((EncryptedValue >> 8) & 0xFF000000)
                    | (EncryptedValue << 0x10) & 0xFF00000000000000uLL
                    | (EncryptedValue >> 8) & 0xFF0000000000LL
                    | (( unsigned int )(*( _DWORD* )(v14_ + 0x1DC0) + 0x2E194962) >> 0x18)
                    | (EncryptedValue << 0x20) & 0xFF000000000000LL
                    | (EncryptedValue << 0x18) & 0xFF00000000LL
                    | ( unsigned __int16 )((( _WORD )Encrypted + 0x4962) << 8)
                    | (EncryptedValue >> 0x28) & 0xFF0000,
                    0x37);
            }

            if (!valid(v13 + 0x20)) return nullptr;
            

            auto Encrypted2 = *( _QWORD* )(v13 + 0x20);

            auto v15 = __ROL8__(
                ( unsigned __int8 )BYTE6(Encrypted2)
                | (Encrypted2 << 0x18) & 0xFF0000000000LL
                | (Encrypted2 >> 0x28) & 0xFF0000LL
                | (Encrypted2 << 0x20) & 0xFF00000000LL
                | Encrypted2 & 0xFF00FF00LL
                | (Encrypted2 << 0x10) & 0xFFFF000000000000uLL,
                0x24);

            auto v16 = ( _QWORD )(BYTE6(v15)
                | (v15 << 0x10) & 0xFF0000000000LL
                | (v15 >> 0x10) & 0xFF0000
                | WORD2(v15) & 0xFF00
                | (( DWORD )v15 << 0x10) & 0xFF000000
                | (v15 << 0x28) & 0xFF00000000000000uLL
                | (v15 << 0x20) & 0xFF00000000LL
                | (v15 >> 8) & 0xFF000000000000LL);

            if (!valid(v16)) return nullptr;
            

            return ( AnvilNext::CameraManager* )v16;
        }

        auto getViewMatrix() -> havok::ubi_matrix
        {
            return *( havok::ubi_matrix* )(( _QWORD )this + 0x160);
        }

        auto getFov() -> havok::fov
        {
            return *( havok::fov* )(( _QWORD )this + 0x1C0);
        }

        auto worldToScreen(const havok::ubiVector3& position, havok::ubiVector2& screen) -> bool
        {
            auto matrix = getViewMatrix();
            auto fov = getFov();

            havok::ubiVector3& right = matrix.view_right;
            havok::ubiVector3& up = matrix.view_up;
            havok::ubiVector3& forward = matrix.view_forward;

            havok::ubiVector3& cam_trans = matrix.view_translation;

            float& fovx = fov.x;
            float& fovy = fov.y;

            const float dx = position.x - cam_trans.x;
            const float dy = position.y - cam_trans.y;
            const float dz = position.z - cam_trans.z;

            const float x = dx * right.x + dy * right.y + dz * right.z;
            const float y = dx * up.x + dy * up.y + dz * up.z;
            const float z = -(dx * forward.x + dy * forward.y + dz * forward.z);

            if (z < 0.0001f) return false;

            const ImVec2 display = ImGui::GetIO().DisplaySize;
            screen.x = display.x * 0.5f * (1.f + (x / fov.x) / z);
            screen.y = display.y * 0.5f * (1.f - (y / fov.y) / z);
            return true;
        }
	};
}