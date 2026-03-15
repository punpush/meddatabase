#pragma once

#include <QString>
#include <QVector>
#include "ekggenerator_export.h"

EKGGENERATOR_EXPORT QString generateEkgString(
    const int samplesCount,
    const double samplingHz
);

EKGGENERATOR_EXPORT QVector<double> parseEkgString(const QString &s);
