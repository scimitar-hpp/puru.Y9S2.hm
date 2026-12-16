#pragma once

#include <string>

namespace RauchUi::Notify
{
    enum class Type
    {
        Info,
        Success,
        Warning,
        Error
    };

    void Push(Type type, std::string title, std::string message = "", float duration = 4.0f);

    void Info(std::string title, std::string message = "", float duration = 4.0f);
    void Success(std::string title, std::string message = "", float duration = 4.0f);
    void Warning(std::string title, std::string message = "", float duration = 4.0f);
    void Error(std::string title, std::string message = "", float duration = 4.0f);

    void Render();
}
