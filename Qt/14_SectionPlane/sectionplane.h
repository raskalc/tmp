#ifndef __SECTIONPLANEEDITOR_H
#define __SECTIONPLANEEDITOR_H

#include <QFile>

#include <qt_openglwidget.h>
#include <mb_placement3d.h>
#include <vsn_material.h>
#include <scenegenerator.h>
#include "controller.h"

using namespace VSN;

#define VSN_ON_SELECTION 0
///////////////////////////////////////////////////////////////////////////////
// 
//
///////////////////////////////////////////////////////////////////////////////
class SectionPlaneEditor : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(SectionPlaneEditor);
public:
    explicit SectionPlaneEditor();
    virtual ~SectionPlaneEditor();
    // section plane count for sample
    static size_t GetSectionPlanesCount() { return 4; }
    bool isValid() const { return m_model; }

public slots:
    void enableChanged(int visible);
    void invertChanged(int invert);

    void offsetChanged (double val);
    void angleA1Changed(double val);
    void angleA2Changed(double val);

    void closeChanged(int val);
    void planeSelect(int val);

    void controllerChanged(bool state);
    void freeSectionChanged(bool state);
    void offsetSectionChanged(bool state);
Q_SIGNALS:
    void updateParameters();
protected:
    void slotFinishBuildRep();
public:
    double GetAngle1() const { return m_angle1; }
    double GetAngle2() const { return m_angle2; }
    double GetOffset() const { return m_offset; }

    bool IsEnabled() const;
    bool IsClosed() const;
    bool IsInverted() const;
protected:
    void updateState();
private:
    virtual void initializeGL();
private:
    SPtr<MbModel> m_model;
    SceneGenerator* m_pSceneGenerator;
#if VSN_ON_SELECTION
    SelectionManagerPtr m_ptrSelectManager;
#endif
    std::vector<SectionPlaneId> m_planes; // section planes list
    SectionPlaneId m_curIdPlane; // current section plane id for edit
    double         m_angle1;
    double         m_angle2;
    double         m_offset;
    std::shared_ptr<Material> m_material;
    Controller::ControllerViews defaultView = Controller::ControllerViews::directCtrl;
    Controller* m_controller;
    void getParameters();
private:
    Q_DISABLE_COPY(SectionPlaneEditor)
};

#endif // __SECTIONPLANEEDITOR_H
