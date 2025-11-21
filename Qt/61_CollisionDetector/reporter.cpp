//
// Created by redcat1
//

#include "reporter.h"
#include "collisiondetector.h"

#include <last.h>

//---------------------------------------------------------------------------------------
// Construct the reporter.
//---
Reporter::Reporter(CollisionDetector& collisionDetector, QObject* parent)
    : QObject(parent)
{
    collisionDetector.Subscribe(this);
}

//---------------------------------------------------------------------------------------
// Add distance to the log output
//---
void Reporter::ReportDistance(const std::string& distReport)
{
    QString str(distReport.c_str());
    emit addDistance(str);
}

//----------------------------------------------------------------------------------------
// Add collision status information to the output log.
// ---
void Reporter::ReportCollisionsState(const std::string& cdetStateReport)
{
    QString str(cdetStateReport.c_str());
    emit addCollisionsState(str);
}
