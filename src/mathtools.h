#pragma once

#include <QObject>
#include <QString>
#include <QVariantMap>

// The typed-expression side of the calculator, for the Scientific and
// Integral modes. Each call returns a map QML can read directly: "ok",
// the number as "value", its display text as "text", and "error" when ok is
// false.
class MathTools : public QObject {
    Q_OBJECT

public:
    explicit MathTools(QObject *parent = nullptr);

    // Evaluates a line such as "sin(30) + 2^10"; "ans" refers to the given
    // previous answer.
    Q_INVOKABLE QVariantMap evaluate(const QString &text, bool degrees, double ans) const;

    // ∫ function dx from the lower to the upper limit. The limits are
    // expressions too, so "pi/2" and "-inf" work.
    Q_INVOKABLE QVariantMap integrate(const QString &function, const QString &from,
                                      const QString &to) const;

    // The error for a graph's function, or an empty string when it draws.
    Q_INVOKABLE QString checkFunction(const QString &function) const;

    static QString formatValue(double value);
};
