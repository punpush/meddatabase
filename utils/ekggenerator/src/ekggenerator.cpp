#include "ekggenerator.h"
#include <QtMath>
#include <QStringList>

QString generateEkgString(const int samplesCount, const double samplingHz)
{
    QVector<double> data;
    data.reserve(samplesCount);

    const double dt = 1.0 / samplingHz;
    double t = 0.0;

    for (int i = 0; i < samplesCount; ++i) {
        const double base = 0.1 * qSin(2 * M_PI * 1.0 * t);
        const double heart = 1.0 * qSin(2 * M_PI * 1.2 * t);
        const double noise = 0.05 * ((qrand() % 2000) / 1000.0 - 1.0);

        double value = base + heart + noise;

        if (fmod(t, 0.8) < dt)
            value += 1.5;

        data.append(value);
        t += dt;
    }

    QStringList parts;
    parts.reserve(samplesCount);
    for (const double v : data)
        parts << QString::number(v, 'f', 4);

    return parts.join(",");
}

QVector<double> parseEkgString(const QString &s)
{
    QVector<double> res;
    const QStringList parts = s.split(",", Qt::SkipEmptyParts);
    res.reserve(parts.size());
    for (const QString &p : parts)
        res.append(p.toDouble());

    return res;
}
