#ifndef __OBJECTSEDITOR_H
#define __OBJECTSEDITOR_H

#include <QObject>
#include <vsn_vision.h>
#include <vsn_viewport.h>
#include <vsn_graphicsscene.h>
#include <vsn_objectpickselection.h>

namespace VSN {

/// transform mode (move, rotate)
enum class TransformModes : uint
{
    Move = 0,
    Rotate = 1,
};

class SceneWidget;
class SceneSegment;
class MathRepresentation;
class ObjectPickSelection;
class ObjectsEditor : public QObject, public VSN::Object
{
    Q_OBJECT
    VSN_OBJECT(ObjectsEditor);
public:
    ObjectsEditor( GraphicsScene * scene, ObjectPickSelection* pickSelection = nullptr);
    virtual ~ObjectsEditor();

public:
    void Hide();
    void Show();

    TransformModes GetTransformMode() const;
    void           SetTransfromMode(TransformModes);

    void AddCylinder();
    void AddCube();

protected:
    void UpdateCubeWidgets();
    void UpdateCylinderWidgets();
    void UpdateWidgets();
    void ShowTransformWidget();

private:
    void ClearWidgets(); // remove all point widgets
    void SetEditObject(SceneSegment*); // change editable object
protected:
    VSN_SLOT(Public, slotMoveObject, void slotMoveObject(SceneWidget*));
    VSN_SLOT(Public, slotRotateObject, void slotRotateObject(SceneWidget*));
    VSN_SLOT(Public, slotEditPointObject, void slotEditPointObject(SceneWidget*));

    VSN_SLOT(Public, slotObjectChoice, void slotObjectChoice(PickSelectionEventPtr, bool));

private:
    GraphicsScene *       m_pScene = nullptr;
    ObjectPickSelection*  m_pickSelection = nullptr;

    std::vector<SceneWidget*> m_widgets;
    SceneWidget *             m_transformWidgets[2] = { nullptr, nullptr };
    TransformModes            m_activeMode   = TransformModes::Move;

    //
    SceneSegment * m_root        = nullptr;
    SceneSegment * m_edit_object = nullptr;
};

} // namespace VSN

#endif
