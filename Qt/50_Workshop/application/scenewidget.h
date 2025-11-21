#ifndef __VSN_SCENEWIDGET_H
#define __VSN_SCENEWIDGET_H

#include <qt_openglwidget.h>
#include <scenegenerator.h>
#include "modeltree.h"

#include "modeleditor.h"
#include "propertyeditor.h"
//#include "treepropertybrowser.h"
#include "scenedocument.h"

using namespace VSN;

/* SceneWidget */
class GraphicSceneWidget : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(GraphicSceneWidget)
public:
    explicit GraphicSceneWidget(QWidget* parent = nullptr);
    ~GraphicSceneWidget() override;
private:
    void initializeGL() override;
public:
    void newFile();
    bool loadFiles(const QStringList& files);
    bool save();
    bool saveAs();
    bool saveFile(const QString& fileName, const QString& total = QString());

    void setDocument(SceneDocument* document);
    SceneDocument* document() const;

    QString userFriendlyCurrentFile();
    QString currentFile() { return m_curFile; }

    ModelTree* modelTree() const { return m_modelTree; }

    inline PropertyEditorWidget* propertyEditor() const { return m_propertyEditor; }
protected:
    VSN_SLOT(Protected, slotFinishBuildScene, void slotFinishBuildScene())
protected:
    void closeEvent(QCloseEvent* event) override;
private slots:
    void documentWasModified();
private:
    void createScene();
    bool maybeSave();
    void setCurrentFile(const QString& fileName);
    QString strippedName(const QString& fullFileName);
private:
    QString m_curFile;
    bool m_isUntitled;

    ModelEditor* m_modelEditor;
    PropertyEditorWidget* m_propertyEditor;

    ModelTree* m_modelTree;
    SceneGenerator* m_pSceneGenerator;
    SceneDocument* m_document;
private:
    Q_DISABLE_COPY(GraphicSceneWidget)
};

#endif // __VSN_RESOURCE_H
