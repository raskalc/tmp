#ifndef __TEXTURE3D_GUI_H
#define __TEXTURE3D_GUI_H

class Texture3DLoading;
class QVBoxLayout;

class ShaderParamsTuningGUI final
{
public:
    ShaderParamsTuningGUI(QVBoxLayout*, Texture3DLoading*);
private:
    void CreateSlider_WidthSamp3D();
    void CreateCheckBox_UseRayIntegration();
    void CreateSlider_Alpha();

    QVBoxLayout* m_vLayout = nullptr;
    Texture3DLoading* m_pTextureLoading = nullptr;
};

#endif // __TEXTURE3D_GUI_H
