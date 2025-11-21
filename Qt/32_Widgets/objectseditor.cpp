#include "objectseditor.h"
#include "utils.h"

#include <vsn_widgets.h>
#include <vsn_graphicsscene.h>
#include <vsn_scenecontent.h>
#include <vsn_transform.h>

#include <last.h>

using namespace VSN;
using namespace Features;

//-----------------------------------------------------------------------------
//  
// ---
ObjectsEditor::ObjectsEditor(GraphicsScene * pScene, ObjectPickSelection* pickSelection)
    : m_pScene(pScene)
    , m_pickSelection(pickSelection)
{  
    m_root = new SceneSegment(pScene->GetSceneContent()->GetRootSegment());

    m_transformWidgets[0]   = new SceneWidget(m_pScene, DefaultModles::baseModel, MbCartPoint3D());
    m_transformWidgets[1] = new SceneWidget(m_pScene, DefaultModles::rotateModel, MbCartPoint3D());

    // assign processes for the axis
    m_transformWidgets[0]->AssignProcess(1, DefaultProcesses::xlocalMove.get());
    m_transformWidgets[0]->AssignProcess(2, DefaultProcesses::ylocalMove.get());
    m_transformWidgets[0]->AssignProcess(3, DefaultProcesses::zlocalMove.get());
    m_transformWidgets[0]->SetVisible(false);

    // assign processes for the each ring
    m_transformWidgets[1]->AssignProcess(1, DefaultProcesses::xRotate.get());
    m_transformWidgets[1]->AssignProcess(2, DefaultProcesses::yRotate.get());
    m_transformWidgets[1]->AssignProcess(3, DefaultProcesses::zRotate.get());
    m_transformWidgets[1]->SetVisible(false);

    Object::Connect(m_transformWidgets[0], &SceneWidget::OnModified, this, &ObjectsEditor::slotMoveObject);
    Object::Connect(m_transformWidgets[1], &SceneWidget::OnModified, this, &ObjectsEditor::slotRotateObject);


    m_edit_object = new SceneSegment(GeometryFactory::Instance()->CreateBox(20, 20, 20), m_root);
    
    UpdateWidgets();

    if (pickSelection)
        Object::Connect(pickSelection, &ObjectPickSelection::ObjectPressed, this, &ObjectsEditor::slotObjectChoice);
}

//-----------------------------------------------------------------------------
//  
// ---
void ObjectsEditor::AddCylinder()
{
    SetEditObject(new SceneSegment(GeometryFactory::Instance()->CreateCylinder(20, 40), m_root));
}

//-----------------------------------------------------------------------------
//  
// ---
void ObjectsEditor::AddCube()
{
    SetEditObject(new SceneSegment(GeometryFactory::Instance()->CreateBox(20, 20, 20), m_root));
}

//-----------------------------------------------------------------------------
//  get box point position by index
// ---
MbCartPoint3D GetBoxPoint(const BoxRep& box, uint index)
{
    MbCartPoint3D p; 

    switch (index)
    {
        case 0: p = MbCartPoint3D(-box.GetWidth()*0.5, -box.GetLength()*0.5, -box.GetHeight()*0.5); break;
        case 1: p = MbCartPoint3D( box.GetWidth()*0.5, -box.GetLength()*0.5, -box.GetHeight()*0.5); break;
        case 2: p = MbCartPoint3D(-box.GetWidth()*0.5,  box.GetLength()*0.5, -box.GetHeight()*0.5); break;
        case 3: p = MbCartPoint3D( box.GetWidth()*0.5,  box.GetLength()*0.5, -box.GetHeight()*0.5); break;
        case 4: p = MbCartPoint3D(-box.GetWidth()*0.5, -box.GetLength()*0.5,  box.GetHeight()*0.5); break;
        case 5: p = MbCartPoint3D( box.GetWidth()*0.5, -box.GetLength()*0.5,  box.GetHeight()*0.5); break;
        case 6: p = MbCartPoint3D(-box.GetWidth()*0.5,  box.GetLength()*0.5,  box.GetHeight()*0.5); break;
        case 7: p = MbCartPoint3D( box.GetWidth()*0.5,  box.GetLength()*0.5,  box.GetHeight()*0.5); break;
    default:
        break;
    }

    return p;
}

//-----------------------------------------------------------------------------
//  get cylinder point position by index
// ---
MbCartPoint3D GetCylinderPoint(const CylinderRep& cylinder, uint index)
{
    MbCartPoint3D p;

    double r = cylinder.GetRadius();
    double h = cylinder.GetHeight();

    switch (index)
    {
    case 0: p = MbCartPoint3D(-r,  0, 0); break;
    case 1: p = MbCartPoint3D( 0, -r, 0); break;
    case 2: p = MbCartPoint3D( 0,  r, 0); break;
    case 3: p = MbCartPoint3D( r,  0, 0); break;
    case 4: p = MbCartPoint3D(-r,  0, h); break;
    case 5: p = MbCartPoint3D( 0, -r, h); break;
    case 6: p = MbCartPoint3D( 0,  r, h); break;
    case 7: p = MbCartPoint3D( r,  0, h); break;
    default:
        break;
    }

    return p;
}

//-----------------------------------------------------------------------------
//  Update point widget positions
// ---
void ObjectsEditor::UpdateWidgets()
{
    UpdateCylinderWidgets();
    UpdateCubeWidgets();
}

//-----------------------------------------------------------------------------
//  
// ---
void ObjectsEditor::UpdateCylinderWidgets()
{
    if (m_edit_object)
    {
        auto cylinder = dynamic_cast<CylinderRep*>(m_edit_object->GetSegmentData()->GetDataReference()->GetRepresentation());
        if(cylinder)
        {
            Transform * transform = nullptr;
            for (auto feature : m_edit_object->GetFeatures())
                if (transform = vobject_cast<Transform*>(feature)) break;

            for (int i = 0; i < 8; ++i)
            {
                if (m_widgets.size() < (i + 1))
                {
                    m_widgets.push_back(new SceneWidget(m_pScene, DefaultModles::rectModel, MbCartPoint3D()));
                    Object::Connect(m_widgets[i], &SceneWidget::OnModified, this, &ObjectsEditor::slotEditPointObject);
                    m_widgets[i]->AssignProcess(0, DefaultProcesses::spaceMove.get());
                    m_widgets[i]->SetCustomKey(NodeKey(i));
                }

                MbCartPoint3D p = GetCylinderPoint(*cylinder, i);

                if (transform)
                    p.Transform(transform->GetMatrix());

                m_widgets[i]->Init(p);
            }
        }
    }
}

//-----------------------------------------------------------------------------
//  
// ---
void ObjectsEditor::UpdateCubeWidgets()
{
    if (m_edit_object)
    {
        auto box = dynamic_cast<BoxRep*>(m_edit_object->GetSegmentData()->GetDataReference()->GetRepresentation());

        if(box)
        {
            Transform * transform = nullptr;
            for (auto feature : m_edit_object->GetFeatures())
                if (transform = vobject_cast<Transform*>(feature)) break;

            for (int i = 0; i < 8; ++i)
            {
                MbCartPoint3D p = GetBoxPoint(*box, i);

                if (transform)
                    p.Transform(transform->GetMatrix());

                if (m_widgets.size() < (i + 1))
                {
                    m_widgets.push_back(new SceneWidget(m_pScene, DefaultModles::rectModel, p));
                    Object::Connect(m_widgets[i], &SceneWidget::OnModified, this, &ObjectsEditor::slotEditPointObject);
                    m_widgets[i]->AssignProcess(0, DefaultProcesses::spaceMove.get());
                    m_widgets[i]->SetCustomKey(NodeKey(i));
                }

                m_widgets[i]->Init(p);
            }
        }
    }
}

//-----------------------------------------------------------------------------
//  
// ---
ObjectsEditor::~ObjectsEditor()
{

}

//-----------------------------------------------------------------------------
//  remove all point widgets
// ---
void ObjectsEditor::ClearWidgets()
{
    for (auto el : m_widgets)
        delete el;

    m_widgets.clear();
}

//-----------------------------------------------------------------------------
//  
// ---
void ObjectsEditor::SetEditObject(SceneSegment* pObj)
{
    if (!m_pickSelection->IsHoverEnabled()) return;
    if (pObj && pObj != m_edit_object)
    {
        m_edit_object = pObj;
        ShowTransformWidget();

        ClearWidgets(); // remove all old point widgets
        UpdateWidgets();// add new point widgets
    };
}

//-----------------------------------------------------------------------------
//  
// ---
void ObjectsEditor::slotMoveObject(SceneWidget * item)
{
    if (m_edit_object)
    {
        Transform * transform = nullptr;
        for ( auto feature : m_edit_object->GetFeatures())
            if( transform = vobject_cast<Transform*>(feature) ) break;

        if (!transform)
        {
            transform = new Transform();
            m_edit_object->AddFeature(transform);
        }

        transform->SetMatrix(item->GetTransform());
        UpdateWidgets();
    }
}

//-----------------------------------------------------------------------------
//  
// ---
void ObjectsEditor::slotRotateObject(SceneWidget * item)
{
    if (m_edit_object)
    {
        Transform * transform = nullptr;
        for (auto feature : m_edit_object->GetFeatures())
            if (transform = vobject_cast<Transform*>(feature)) break;

        if (!transform)
        {
            transform = new Transform();
            m_edit_object->AddFeature(transform);
        }

        transform->SetMatrix(item->GetTransform());
        UpdateWidgets();
    }
}

//-----------------------------------------------------------------------------
//  
// ---
void ObjectsEditor::slotEditPointObject(SceneWidget * item)
{
    if (m_edit_object)
    {
        auto box = dynamic_cast<BoxRep*>(m_edit_object->GetSegmentData()->GetDataReference()->GetRepresentation());

        if( box ) // editable object is box
        {
            Transform * transform = nullptr;
            for (auto feature : m_edit_object->GetFeatures())
                if (transform = vobject_cast<Transform*>(feature)) break;

            MbCartPoint3D src_point = GetBoxPoint(*box, static_cast<uint>(item->GetCustomKey().GetKey()));
            MbCartPoint3D dst_point = item->GetOrigin();
            if (transform)
            {
                MbPlacement3D placement(transform->GetMatrix());
                dst_point.Transform(placement.GetMatrixInto());
            }

            MbVector3D dir(src_point, dst_point);
            dir *= 0.5;
            src_point += dir;

            box->SetWidth(fabs(src_point.x*2.0));
            box->SetLength(fabs(src_point.y*2.0));
            box->SetHeight(fabs(src_point.z*2.0));

            if (!transform)
            {
                transform = new Transform();
                m_edit_object->AddFeature(transform);
            }

            dir.Transform(transform->GetMatrix());
            transform->Move(dir);
            m_transformWidgets[static_cast<uint>(m_activeMode)]->Init(transform->GetMatrix());

            UpdateCubeWidgets();
        }

        auto cylinder = dynamic_cast<CylinderRep*>(m_edit_object->GetSegmentData()->GetDataReference()->GetRepresentation());

        if (cylinder) // editable object is cylinder
        {
            Transform * transform = nullptr;
            for (auto feature : m_edit_object->GetFeatures())
                if (transform = vobject_cast<Transform*>(feature)) break;

            MbCartPoint3D src_point = GetCylinderPoint(*cylinder, static_cast<uint>(item->GetCustomKey().GetKey()));
            MbCartPoint3D dst_point = item->GetOrigin();
            if (transform)
            {
                MbPlacement3D placement(transform->GetMatrix());
                dst_point.Transform(placement.GetMatrixInto());
            }


            cylinder->SetRadius(MbCartPoint().DistanceToPoint(MbCartPoint(dst_point.x, dst_point.y)));
            if(item->GetCustomKey().GetKey() > 3)
                cylinder->SetHeight((std::max)(dst_point.z, 1.0));
            else
            {
                cylinder->SetHeight((std::max)(cylinder->GetHeight()-dst_point.z*0.5, 1.0));

                if (!transform)
                {
                    transform = new Transform();
                    m_edit_object->AddFeature(transform);
                }

                // direction to move origin
                MbVector3D dir(0,0, dst_point.z*0.5);
                dir.Transform(transform->GetMatrix());

                transform->Move(dir);
                m_transformWidgets[static_cast<uint>(m_activeMode)]->Init(transform->GetMatrix());
            }

            UpdateCylinderWidgets();
        }
    }
}

//-----------------------------------------------------------------------------
//  
// ---
void ObjectsEditor::Hide()
{
    for (auto w : m_widgets)
        w->SetVisible(false);

    m_transformWidgets[0]->SetVisible(false);
    m_transformWidgets[1]->SetVisible(false);

    m_root->SetVisible(false);

    m_pickSelection->SetHoverEnabled(false);
}

//-----------------------------------------------------------------------------
//  
// ---
void ObjectsEditor::Show()
{
    for (auto w : m_widgets)
        w->SetVisible(true);

    ShowTransformWidget();

    m_root->SetVisible(true);

    m_pickSelection->SetHoverEnabled(true);
}

//-----------------------------------------------------------------------------
//  
// ---
TransformModes ObjectsEditor::GetTransformMode() const
{
    return m_activeMode;
}

//-----------------------------------------------------------------------------
//  change widget
// ---
void ObjectsEditor::SetTransfromMode(TransformModes mode)
{
    m_transformWidgets[static_cast<uint>(m_activeMode)]->SetVisible(false);  
    m_activeMode = mode;
    ShowTransformWidget();
}

//-----------------------------------------------------------------------------
//  show one of two widgets (move, rotate)
// ---
void ObjectsEditor::ShowTransformWidget()
{
    m_transformWidgets[static_cast<uint>(m_activeMode)]->SetVisible(false);

    if (m_edit_object)
    {
        MbMatrix3D m;
        for (auto feature : m_edit_object->GetFeatures())
            if (Transform * transform = vobject_cast<Transform*>(feature))
            {
                m = transform->GetMatrix();
                break;
            };

        m_transformWidgets[static_cast<uint>(m_activeMode)]->Init(m);
        m_transformWidgets[static_cast<uint>(m_activeMode)]->SetVisible(true);
    }
}

//-----------------------------------------------------------------------------
//  select
// ---
void ObjectsEditor::slotObjectChoice(PickSelectionEventPtr event, bool bMulti)
{
    VSN_UNUSED(bMulti);
    if (event->LButton())
        SetEditObject(m_pScene->GetSceneContent()->GetSegment(event->GetEssenceKey()));  
}
