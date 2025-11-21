////////////////////////////////////////////////////////////////////////////////
/**
  \file Класс ReadWriteLic представляет статические методы для загрузки, сохранения и
        применения ключа из файла c3d.lic, который располагается в папке пользователя.
  \brief \ru
         \en NO TRANSLATION \~

*/
////////////////////////////////////////////////////////////////////////////////

#ifndef __VSN_READWRITELIC_H
#define __VSN_READWRITELIC_H

#include <string>
#include <vsn_global.h>

/** \brief \ru ВНИМАНИЕ! Этот файл не является частью API Vision. Этот заголовочный файл может изменяться от версии
               к версии без предупреждения или полностью удаляться.
           \en WARNING! The file is not a part of API Vision. This header file can be changed from a version
               to a version with no warning or completely deleted.\~
*/

class ReadWriteLic
{
public:
    /// \ru Применить ключ. \en NO TRANSLATION
    bool static ApplyKey(const std::string& key, const std::string& signature);
    /// \ru Загрузить ключ. \en NO TRANSLATION
    bool static LoadKey(std::string& key, std::string& signature);
    /// \ru Сохранить ключ. \en NO TRANSLATION
    bool static SaveKey(const std::string& key, const std::string& signature);

private:
    /// \ru NO TRANSLATION \en NO TRANSLATION
    std::string  static LicenseFilePath();
private:
    static const std::string m_keyFile;
    static const std::string m_path;
};

#endif /* __VSN_READWRITELIC_H */
