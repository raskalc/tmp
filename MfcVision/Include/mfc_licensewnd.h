///////////////////////////////////////////////////////////////////////////////
/**
  \file
  \brief \ru ВНИМАНИЕ! Этот файл не является частью API Vision. Он необходим для иллюстрации использования
               ядра Vision с библиотекой MFC и ее классами. Этот заголовочный файл может изменяться от версии
               к версии без предупреждения или полностью удаляться.
           \en WARNING! The file is not a part of API Vision. It is needed to illustrate how to use the Vision kernel
               with MFC library and its classes. This header file can be changed from a version to a version with
               no warning or completely deleted.\~
*/
///////////////////////////////////////////////////////////////////////////////

#ifndef __MFC_LICENSEWND_H
#define __MFC_LICENSEWND_H

#include <afxwin.h>
#include <mfc_visiondef.h>

namespace VSN {

namespace MfcVision {

//------------------------------------------------------------------------------
/** \brief \ru Класс окна для активации лицензии.
           \en License activation window class. \~
*/
// ---
class MFC_CLASS LicenseWnd : public CDialog
{
public:
    /// \ru Конструктор по умолчанию. \en Default constructor.
    LicenseWnd();
    /// \ru Деструктор. \en Destructor.
    ~LicenseWnd();
public:
    /// \ru NO TRANSLATION \en NO TRANSLATION
    bool Activate();
protected:
    DECLARE_MESSAGE_MAP()
private:
    enum
    {
        IDC_BUTTON_ACTIVATE = 1004,
        IDC_BUTTON_CONTINUE = 1005,
    };
private:
    /// \ru NO TRANSLATION \en NO TRANSLATION
    BOOL OnInitDialog() override;
    /// \ru NO TRANSLATION \en NO TRANSLATION
    afx_msg void OnActivateClick();
    /// \ru NO TRANSLATION \en NO TRANSLATION
    afx_msg void OnContinueClick();
private:
    std::unique_ptr<CFont> m_GuiFont;
    std::unique_ptr<CStatic> m_staticInfo;
    std::unique_ptr<CStatic> m_staticKey;
    std::unique_ptr<CStatic> m_staticSignature;

    std::unique_ptr<CEdit> m_editKey;
    std::unique_ptr<CEdit> m_editSignature;

    std::unique_ptr<CButton> m_checkSaveKey;

    std::unique_ptr<CButton> m_buttonActivate;
    std::unique_ptr<CButton> m_buttonContinue;
};

} // namespace MfcVision

} // namespace VSN

#endif /* __MFC_LICENSEWND_H */
