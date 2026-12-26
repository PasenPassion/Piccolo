#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "runtime/core/math/vector3.h"
#include "runtime/core/math/quaternion.h"

namespace Piccolo
{
    class GObject;

    // Command interface
    class ICommand
    {
    public:
        virtual ~ICommand() = default;

        virtual void execute() = 0;
        virtual void undo() = 0;
    };

    // Transform command
    class TransformCommand : public ICommand
    {
    public:
        TransformCommand(
            std::weak_ptr<GObject> object,
            const Vector3& old_position,
            const Quaternion& old_rotation,
            const Vector3& old_scale,
            const Vector3& new_position,
            const Quaternion& new_rotation,
            const Vector3& new_scale);

        void execute() override;
        void undo() override;

    private:
        void applyTransform(
            const Vector3& position,
            const Quaternion& rotation,
            const Vector3& scale);

        std::weak_ptr<GObject> m_object;

        Vector3 m_old_position;
        Quaternion m_old_rotation;
        Vector3 m_old_scale;

        Vector3 m_new_position;
        Quaternion m_new_rotation;
        Vector3 m_new_scale;
    };

    // Manage editor undo and redo history
    class UndoRedoManager
    {
    public:
        UndoRedoManager() = default;
        ~UndoRedoManager() = default;

        void executeCommand(std::unique_ptr<ICommand> command);
        void addExecutedCommand(std::unique_ptr<ICommand> command);

        void undo();
        void redo();
        void clear();

        bool canUndo() const { return !m_undo_stack.empty(); }
        bool canRedo() const { return !m_redo_stack.empty(); }

        size_t getUndoCount() const { return m_undo_stack.size(); }
        size_t getRedoCount() const { return m_redo_stack.size(); }

    private:
        void pushUndoCommand(std::unique_ptr<ICommand> command);

        static constexpr size_t k_max_history_size = 100;

        std::vector<std::unique_ptr<ICommand>> m_undo_stack;
        std::vector<std::unique_ptr<ICommand>> m_redo_stack;
    };
}