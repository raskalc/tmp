#include "texture3d.h"

#include <sstream>

#include <QFile>
#include <qt_aboutscenewidget.h>
#include <vsn_renderstatistics.h>
#include <vsn_renderpostprocess.h>
#include <vsn_segmentfeatures.h>
#include <vsn_objectmap.h>
#include <vsn_texture3d.h>
#include <vsn_colorarray.h>

#include <last.h>

std::string shaderSrc()
{
    return std::string() +
        "// #version 110\n"
        "#version 120\n"

        "#extension GL_EXT_gpu_shader4 : require\n"
        "// #extension GL_EXT_gpu_shader4 : enable\n"

        "#extension GL_ARB_shader_texture_lod : require\n"

        "varying vec2 VSN_TEXCOORD;"

        "uniform sampler2D VSN_SCENE_COLOR_TEXTURE;"
        "uniform sampler2D VSN_SCENE_DEPTH_TEXTURE;"
        "uniform mat4 VSN_INV_VIEW_PROJECTION;"

        "uniform sampler3D ValueTexture;"
        "uniform sampler1D CoverTexture;"

        "uniform mat4 WorldToTexture;"

        "vec3 ToWorld(vec2 texCoord, float depth)"
        "{"
        "    vec3 screenPos = vec3(texCoord.xy, depth);"
        "    vec4 clipSpace = vec4(screenPos * 2.0 - vec3(1.0), 1.0);"
        "    vec4 position = VSN_INV_VIEW_PROJECTION * clipSpace;"

        "    return position.xyz / position.w;"
        "}"

        "// Texture3D_OneDimension_HalfApperture\n"
        "uniform int iWidthSamp3D;"

        "uniform int bUseRayIntegration;"

        "uniform float fAlpha;"

        "vec4 ComputeSingle(vec2 vTexCoord)"
        "{"
        "    float depth = texture2D(VSN_SCENE_DEPTH_TEXTURE, vTexCoord).x;"
        "    vec4 accum = vec4(0.0);"

        "    const int steps = 100;"
        "    float depth_step = 1.0 / float(steps);"

        "    float total_transparency = 1.0;"

        "    int iNumSamples = 0;"

        "    for (float d = depth; d >= 0.0 && accum.a < 1.0; d -= depth_step)"
        "    // for (float d = 0.0; d <= depth && accum.a < 1.0; d += depth_step)\n"
        "    {"
        "        vec3 worldPos = ToWorld(VSN_TEXCOORD, d);"
        "        vec3 valueCoord = (WorldToTexture * vec4(worldPos, 1.0)).xyz;"
        "        vec4 tex3Dvalue;"

        "        if (!bool(bUseRayIntegration))"
        "        {"
        "            // prev\n"
        "            // tex3Dvalue = texture3DLod(ValueTexture, valueCoord, 0.0);\n"
        "            // new\n"
        "            tex3Dvalue = texture3DLod(ValueTexture, valueCoord, 2.0) * 1.2;"
        "        }"
        "        else"
        "        {"
        "            tex3Dvalue = texture3DLod(ValueTexture, valueCoord, 0.0);"

        "            vec4 tex3Dvalue_add = texture3DLod(ValueTexture, valueCoord, float(iWidthSamp3D));"

        "            // Major and Minor Smoothed Coeffs\n"
        "            // float alpha = 0.01;\n"
        "            float betta = 1.0 - fAlpha;\n"

        "            tex3Dvalue = tex3Dvalue * fAlpha + tex3Dvalue_add * betta;"
        "        }"

        "        if (tex3Dvalue.a > 0.0)"
        "        {"
        "            vec4 sample = texture1D(CoverTexture, tex3Dvalue.a);"

        "            float opaque = sample.a;"
        "            // float opaque = 0.9;\n"
        "            float transparency = 1.0 - opaque;"

        "            total_transparency *= transparency;"

        "            if (!bool(bUseRayIntegration))"
        "            {"
        "                // Find Max Alpha\n"
        "                if (sample.a > accum.a)"
        "                    accum = sample;"
        "            }"
        "            else"
        "            {"
        "                // Integrating Colors\n"
        "                // accum.rgb *= transparency;\n"
        "                accum.rgb += sample.rgb * opaque;"
        "                // accum.rgb += sample.rgb;\n"

        "                ++iNumSamples;"
        "            }"
        "        }"
        "    }"

        "    if (bool(bUseRayIntegration))"
        "    {"
        "        if (iNumSamples > 0)"
        "            accum.rgb /= (float(iNumSamples) / 5.0);"

        "        // Integrating Alphas\n"
        "        //        accum.rgb /= 5.0;\n"
        "        float total_opaque = 1.0 - total_transparency;"
        "        accum.a = total_opaque;"
        "    }"

        "    vec4 colorTex = texture2D(VSN_SCENE_COLOR_TEXTURE, vTexCoord);"
        "    // ??? Color and Alpha Saturation\n"
        "    return vec4(mix(colorTex.rgb, accum.rgb, accum.a / (colorTex.a + accum.a)), max(colorTex.a, accum.a));"
        "    // return colorTex;\n"
        "}"

        "void main(void)"
        "{"
        "    vec4 vExact = ComputeSingle(VSN_TEXCOORD);"
        "    gl_FragColor = vExact;"
        "}";
}

std::string shaderSrc_fromFile()
{
    std::ifstream fin("D:\\WorkSpace\\branch_Texture3D\\Examples\\Qt\\10_Texture3d\\texture3d_new.frag");

    std::string strShaderCode;
    while (!fin.eof())
    {
        //std::string strTemp;
        char strTemp[1024];
        fin.getline(strTemp, 1024, '\n');
        strShaderCode += strTemp;
        strShaderCode += "\n";
    }

    return strShaderCode;
}

static Texture3D* loadTexture3D(Matrix3DF& transform)
{
    QFile file(":/res/fv_texture3d.dat");
    if (!file.open(QFile::ReadOnly))
        return nullptr;

    QByteArray fileData = file.readAll();
    file.close();

    QDataStream dataStream(fileData);
    dataStream.setByteOrder(QDataStream::LittleEndian);

    // рахмер x-y-z сетки
    uint32_t sizeX, sizeY, sizeZ;
    dataStream >> sizeX;
    dataStream >> sizeY;
    dataStream >> sizeZ;

    // положение бокса
    Vector3DF origin;
    dataStream >> origin.x;
    dataStream >> origin.y;
    dataStream >> origin.z;

    // оси бокса
    Vector3DF axis[3];
    for (int i = 0; i < 3; i++)
    {
        dataStream >> axis[i].x;
        dataStream >> axis[i].y;
        dataStream >> axis[i].z;
    }

    transform = {
        axis[0].x, axis[0].y, axis[0].z, 0.0f,
        axis[1].x, axis[1].y, axis[1].z, 0.0f,
        axis[2].x, axis[2].y, axis[2].z, 0.0f,
        origin.x,  origin.y,  origin.z,  1.0f
    };

    // линейный массив значений в порядке обхода z-y-x
    auto size = sizeX * sizeY * sizeZ;
    std::vector<float> values(size);
    dataStream.readRawData(reinterpret_cast<char *>(values.data()), 
        static_cast<int>(values.size() * sizeof(float)));

    const size_t bgra = 4;
    auto count = sizeX * sizeY * bgra;
    std::vector<const unsigned char*> texData;
    for (uint32_t z = 0; z < sizeZ; z++)
    {
        unsigned char* slice = new unsigned char[count];
        for (uint32_t y = 0; y < sizeY; y++)
        {
            for (uint32_t x = 0; x < sizeX; x++)
            {
                int value_index = z + sizeZ * y + sizeY * sizeZ * x;
                float value = values[value_index];
                auto sliceNum = (y * sizeX + x)* bgra;
                slice[sliceNum + 0] = 255;
                slice[sliceNum + 1] = 255;
                slice[sliceNum + 2] = 255;
                slice[sliceNum + 3] = 0;
                // 0 - отсутствие данных
                if (value != 0.0f)
                    slice[sliceNum + 3] = value * 255;
            }
        }
        texData.push_back(slice);
    }
    auto texture3D = new Texture3D();
    texture3D->Init(TextureFormat::BGRA, SizeI(sizeX, sizeY), texData);
    texture3D->SetFilters(TextureFilter::LinearLinear, TextureFilter::LinearLinear);
    texture3D->SetWrap(TextureWrap::NoRepeate, TextureWrap::NoRepeate, TextureWrap::NoRepeate);
    // удалить данные
    for (auto it: texData)
        delete it;
    return texture3D;
}

/* Texture3DLoading */
Texture3DLoading::Texture3DLoading()
    : m_pModel(nullptr)
    , m_pSceneGenerator(new SceneGenerator())
{
    QFile file(":/res/fv_model.c3d");
    if (!file.open(QFile::ReadOnly))
        return;

    QByteArray byteData = file.readAll();
    m_pModel = m_pSceneGenerator->LoadModel(byteData.constData(), byteData.length());

    // initialization of camera zoom control with special parameters
    PrCameraZoomMove* pProcessZoom = new PrCameraZoomMove(graphicsScene(), sceneContent()->GetRootSegment());
    pProcessZoom->SetMouseButtonsActivate({ VSN::mb_LButton });
    pProcessZoom->SetKeyboardButtonsActivate({ VSN::kc_Shift });
    pProcessZoom->SetActivationIfKeyPressed(true);

    QtVision::createProcessesCameraControls(graphicsEngine(), { QtVision::pt_Orbit | QtVision::pt_Pan });

    std::stringstream pixelShader(shaderSrc());
    RenderPostProcess* pPostProcess = new RenderPostProcess(pixelShader);

    Matrix3DF transform;
    Texture3D* tex3d = loadTexture3D(transform);
    pPostProcess->AddTexture("ValueTexture", tex3d);
    pPostProcess->AddMatrix("WorldToTexture", transform.Div());
    m_pPostProcess = pPostProcess;

    m_pPostProcess->AddUniformValue("iWidthSamp3D", m_iWidthSamp3D);
    m_pPostProcess->AddUniformValue("bUseRayIntegration", static_cast<int32_t>(m_bUseRayIntegration));
    m_pPostProcess->AddUniformValue("fAlpha", m_fAlpha);

    ColorsArray* paletteColors = new ColorsArray {
        {0, 0, 255, 0}, {0, 100, 255, 13}, {0, 185, 255, 13}, {0, 255, 255, 25},
        {0, 255, 159, 38}, {0, 255, 0, 51}, {159, 255, 0, 77}, {255, 255, 0, 102},
        {255, 185, 0, 128}, {255, 100, 0, 153}, {255, 0, 0, 205}
    };
    pPostProcess->AddTexture("CoverTexture", paletteColors);
    graphicsScene()->SetPostProcess(pPostProcess);
}

int32_t Texture3DLoading::GetWidthSamp3D() const { return m_iWidthSamp3D; }

void Texture3DLoading::SetWidthSamp3D(int32_t i)
{
    m_pPostProcess->AddUniformValue("iWidthSamp3D", i);
    m_iWidthSamp3D = i;
}

bool Texture3DLoading::GetUseRayIntegration() const { return m_bUseRayIntegration; }

void Texture3DLoading::SetUseRayIntegration(bool b)
{ 
    m_pPostProcess->AddUniformValue("bUseRayIntegration", static_cast<int32_t>(b));
    m_bUseRayIntegration = b;
}

float Texture3DLoading::GetAlpha() const { return m_fAlpha; }

void Texture3DLoading::SetAlpha(float f)
{
    m_pPostProcess->AddUniformValue("fAlpha", f);
    m_fAlpha = f;
}

//-----------------------------------------------------------------------------
//
// ---
Texture3DLoading::~Texture3DLoading()
{
    VSN_ASSERT(m_pSceneGenerator == nullptr);
}

//-----------------------------------------------------------------------------
//
// ---
float Texture3DLoading::smoothTransitionDuration() const
{ return graphicsView()->GetSmoothTransitionDuration(); }

//-----------------------------------------------------------------------------
//
// ---
void Texture3DLoading::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->GetCamera()->SetUpVector(Vector3DF::zAxis);
    viewport()->GetCamera()->SetDefaultUpVector(Vector3DF::zAxis);
    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);

    viewport()->SetPixelCullingSize(25);
    mainLight()->SetPosition(100.0f, 100.0f, 100.0f);
    mainLight()->SetDoubleSided(false);

    Light* pLight = graphicsScene()->CreateExtraLight();
    pLight->SetType(Light::DirectionLight);
    pLight->SetPosition(-100.0f, -1.0f, -1.0f);
    pLight->SetDiffuseColor(Color(0.2f, 0.2f, 0.2f, 1.0f));
    pLight->SetDoubleSided(false);

    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);

    GlobalFlags::SetFaceCulling(CullFaces::Back);

    // Render Statistics
    setAboutSceneWidget(new QtVision::QtAboutSceneWidget(this));
    RenderStatistics::SetActivation(true);

    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    QApplication::setOverrideCursor(Qt::WaitCursor);

    ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
    Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &Texture3DLoading::slotFinishBuildRep);
    Object::Connect(viewport(), &Viewport::RefreshScreen, this, &QtOpenGLWidget::repaintWidget);
    if (OrientationMarker* pMarker = graphicsView()->GetOrientationMarker()) 
    {
        pMarker->SetStyle(OrientationMarker::Style::BoxMarker);
        pMarker->SetEnabled(true);
    }
    m_pSceneGenerator->CreateSceneSegment(m_pModel, pTopSegment);
    m_pSceneGenerator->StartBuildGeometry();
}

//-----------------------------------------------------------------------------
//
// ---
void Texture3DLoading::slotFinishBuildRep()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    QApplication::restoreOverrideCursor();
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void Texture3DLoading::slotSmoothTransitionChanged(bool state)
{
    graphicsView()->SetSmoothTransition(state);
}

//-----------------------------------------------------------------------------
//
// ---
void Texture3DLoading::slotSmoothTransitionDurationChanged(double duration)
{
    graphicsView()->SetSmoothTransitionDuration(static_cast<float>(duration));
}
