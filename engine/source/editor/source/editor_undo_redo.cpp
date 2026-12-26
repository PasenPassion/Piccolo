#include "editor/include/editor_undo_redo.h"

#include <utility>

#include "runtime/function/framework/object/object.h"
#include "runtime/function/framework/component/transform/transform_component.h"

namespace Piccolo
{
    TransformCommand::TransformCommand(
        std::weak_ptr<GObject> object,
        const Vector3& old_position,
        const Quaternion& old_rotation,
        const Vector3& old_scale,
        const Vector3& new_position,
        const Quaternion& new_rotation,
        const Vector3& new_scale)
        : m_object(object),
          m_old_position(old_position),
          m_old_rotation(old_rotation),
          m_old_scale(old_scale),
          m_new_position(new_position),
          m_new_rotation(new_rotation),
          m_new_scale(new_scale)
    {
    }

    void TransformCommand::applyTransform(
        const Vector3& position,
        const Quaternion& rotation,
        const Vector3& scale)
    {
        std::shared_ptr<GObject> object = m_object.lock();

        if (!object)
        {
            return;
        }

        TransformComponent* transform =
            object->tryGetComponent(TransformComponent);

        if (!transform)
        {
            return;
        }

        transform->setPosition(position);
        transform->setRotation(rotation);
        transform->setScale(scale);
    }

    void TransformCommand::execute()
    {
        applyTransform(m_new_position, m_new_rotation, m_new_scale);
    }

    void TransformCommand::undo()
    {
        applyTransform(m_old_position, m_old_rotation, m_old_scale);
    }

    void UndoRedoManager::executeCommand(std::unique_ptr<ICommand> command)
    {
        if (!command)
        {
            return;
        }

        command->execute();
        pushUndoCommand(std::move(command));
    }

    void UndoRedoManager::addExecutedCommand(std::unique_ptr<ICommand> command)
    {
        if (!command)
        {
            return;
        }

        pushUndoCommand(std::move(command));
    }

    void UndoRedoManager::pushUndoCommand(std::unique_ptr<ICommand> command)
    {
        // A new operation invalidates the redo history
        m_redo_stack.clear();

        m_undo_stack.push_back(std::move(command));

        // Limit history size
        if (m_undo_stack.size() > k_max_history_size)
        {
            m_undo_stack.erase(m_undo_stack.begin());
        }
    }

    void UndoRedoManager::undo()
    {
        if (!canUndo())
        {
            return;
        }

        std::unique_ptr<ICommand> command = std::move(m_undo_stack.back());
        m_undo_stack.pop_back();

        command->undo();

        m_redo_stack.push_back(std::move(command));
    }

    void UndoRedoManager::redo()
    {
        if (!canRedo())
        {
            return;
        }

        std::unique_ptr<ICommand> command = std::move(m_redo_stack.back());
        m_redo_stack.pop_back();

        command->execute();

        m_undo_stack.push_back(std::move(command));
    }

    void UndoRedoManager::clear()
    {
        m_undo_stack.clear();
        m_redo_stack.clear();
    }
}
