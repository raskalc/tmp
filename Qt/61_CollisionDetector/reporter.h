#ifndef __VSN_REPORTER_H
#define __VSN_REPORTER_H

#include <qobject.h>
#include <vsn_global.h>


class CollisionDetector;

///////////////////////////////////////////////////////////////////////////////
//
// This class is responsible for providing diagnostic information from the
// collision detector.
//
///////////////////////////////////////////////////////////////////////////////
class Reporter : public QObject
{
    Q_OBJECT
public:
    /// Construct the reporter.
    /**
      \param parent - The object owning the reporter.
    */
    Reporter(CollisionDetector&, QObject* parent);
    ~Reporter() override = default;

public:
    // Add distance to log the output.
    void ReportDistance(const std::string&);
    // Add collision status information to the output log.
    void ReportCollisionsState(const std::string&);

public Q_SLOTS:

Q_SIGNALS:
    // The event that the journal subscription changed.
    void addDistance(const QString& text);
    void addCollisionsState(const QString& text);

private:
    VSN_DISABLE_COPY(Reporter);
};


#endif //__VSN_REPORTER_H
