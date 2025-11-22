#pragma once
#include <Editor/CommandHistorySettings.hpp>
#include <Editor/Components/ICommand.hpp>
#include <Engine/Events/Delegate.hpp>
#include <memory>
#include <stack>

class COMMAND_HISTORY_API CommandHistory {
public:
    // Выполнение новой команды
    static void ExecuteCommand(std::unique_ptr<ICommand> cmd);

    // Отмена последней команды
    static void Undo();

    // Возврат ранее отменённой команды
    static void Redo();

    static bool CanUndo();
    static bool CanRedo();

    // Очистка стека redo при выполнении новой команды
    static void ClearRedoStack();

    static size_t GetCurrentStep();

    static inline Delegate<void()> onHistoryChanged;

private:
    static inline size_t step{ 0 };
    static inline std::stack<std::unique_ptr<ICommand>> m_undoStack;
    static inline std::stack<std::unique_ptr<ICommand>> m_redoStack;
};
