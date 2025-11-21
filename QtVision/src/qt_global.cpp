////////////////////////////////////////////////////////////////////////////////
/** 
  \file
  \brief \ru Глобальные объявления типов и определения.
         \en Global type declarations and defines. \~
*/
////////////////////////////////////////////////////////////////////////////////
#include <qt_global.h>
#include <QByteArray>
#include <QDebug>
#include <QMutex>
#include <QTime>

#include <last.h>

using namespace VSN;
namespace VSN {

namespace Utils {

QT_FUNC(void) dumpBacktrace(int maxdepth)
{
    Q_UNUSED(maxdepth)
}

QT_FUNC(void) writeAssertLocation(const char* msg)
{
    Q_UNUSED(msg)
}

} // Utils

} // namespace VSN


