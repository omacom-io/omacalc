#include "mathtools.h"

#include "backend.h"
#include "expression.h"

#include <cmath>

MathTools::MathTools(QObject *parent) : QObject(parent) {}

QString MathTools::formatValue(double value) {
    if (std::isinf(value))
        return value > 0 ? QStringLiteral("∞") : QStringLiteral("−∞");
    // Noise like sin(π) = 1.2e-16 is a zero for anyone reading the display.
    if (std::fabs(value) < 1e-14)
        value = 0;
    QString text = Backend::groupDigits(Backend::formatNumber(value));
    text.replace(QLatin1Char('-'), QStringLiteral("−"));
    return text;
}

QVariantMap MathTools::evaluate(const QString &text, bool degrees, double ans) const {
    QVariantMap result;
    const Expression expression =
        Expression::compile(text, {QStringLiteral("ans")}, degrees);
    if (!expression.isValid()) {
        result.insert(QStringLiteral("ok"), false);
        result.insert(QStringLiteral("error"), expression.error());
        return result;
    }
    const double value = expression.evaluate(&ans);
    if (std::isnan(value)) {
        result.insert(QStringLiteral("ok"), false);
        result.insert(QStringLiteral("error"), tr("Undefined"));
        return result;
    }
    result.insert(QStringLiteral("ok"), true);
    result.insert(QStringLiteral("value"), value);
    result.insert(QStringLiteral("text"), formatValue(value));
    return result;
}

QVariantMap MathTools::integrate(const QString &function, const QString &from,
                                 const QString &to) const {
    QVariantMap result;
    result.insert(QStringLiteral("ok"), false);

    const Expression integrand = Expression::compile(
        Expression::withoutAssignment(function), {QStringLiteral("x")});
    if (!integrand.isValid()) {
        result.insert(QStringLiteral("error"), integrand.error());
        return result;
    }

    const Expression lower = Expression::compile(from);
    const Expression upper = Expression::compile(to);
    if (!lower.isValid() || !upper.isValid()) {
        result.insert(QStringLiteral("error"),
                      tr("Limits: %1").arg(lower.isValid() ? upper.error() : lower.error()));
        return result;
    }
    const double a = lower.evaluate();
    const double b = upper.evaluate();
    result.insert(QStringLiteral("from"), a);
    result.insert(QStringLiteral("to"), b);

    const IntegralResult integral = ::integrate(integrand, a, b);
    if (!integral.ok) {
        result.insert(QStringLiteral("error"), integral.error);
        return result;
    }
    result.insert(QStringLiteral("ok"), true);
    result.insert(QStringLiteral("value"), integral.value);
    result.insert(QStringLiteral("text"), formatValue(integral.value));
    result.insert(QStringLiteral("errorEstimate"), integral.errorEstimate);
    result.insert(QStringLiteral("converged"), integral.converged);
    return result;
}

QString MathTools::checkFunction(const QString &function) const {
    if (function.trimmed().isEmpty())
        return QString();
    const Expression expression = Expression::compile(
        Expression::withoutAssignment(function), {QStringLiteral("x")});
    return expression.isValid() ? QString() : expression.error();
}
