#include <Editor/Components/CommandHistory.hpp>
//#include <Editor/Components/OverViewPortGUI.hpp>

void CommandHistory::ExecuteCommand(std::unique_ptr<ICommand> cmd)
{
    //if (OverViewPortGUI::physicsActive || OverViewPortGUI::pause) return;
    ClearRedoStack();
    m_undoStack.push(std::move(cmd));
    step++;
    onHistoryChanged();
}

void CommandHistory::Undo()
{
    if (m_undoStack.empty()) return;
    auto cmd = std::move(m_undoStack.top());
    m_undoStack.pop();
    cmd->Unexecute();
    m_redoStack.push(std::move(cmd));
    step--;
    onHistoryChanged();
}

void CommandHistory::Redo()
{
    if (m_redoStack.empty()) return;
    auto cmd = std::move(m_redoStack.top());
    m_redoStack.pop();
    cmd->Execute();
    m_undoStack.push(std::move(cmd));
    step++;
    onHistoryChanged();
}

bool CommandHistory::CanUndo()
{
    return !m_undoStack.empty();
}

bool CommandHistory::CanRedo()
{
    return !m_redoStack.empty();
}

void CommandHistory::ClearRedoStack()
{
    m_redoStack = std::stack<std::unique_ptr<ICommand>>();
}

size_t CommandHistory::GetCurrentStep()
{
    return step;
}
