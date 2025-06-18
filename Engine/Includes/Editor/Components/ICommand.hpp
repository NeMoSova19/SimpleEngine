#pragma once

// Базовый интерфейс для всех команд
class ICommand {
public:
    virtual ~ICommand() {}
    virtual void Execute() = 0;   // Метод выполнения команды
    virtual void Unexecute() = 0; // Метод отмены команды
};
