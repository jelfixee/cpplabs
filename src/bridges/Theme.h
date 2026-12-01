#pragma once

#include <QColor>
#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

// Единый источник цветов интерфейса. Все QML-компоненты должны брать цвета
// отсюда, а не задавать их литералами — тогда переключение темы мгновенно
// обновляет страницы, панели, таблицы, графики и блок-схемы.
class Theme : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit Theme(QObject *parent = nullptr);

    Q_PROPERTY(QString theme READ theme WRITE setTheme NOTIFY themeChanged)

    Q_PROPERTY(QColor backgroundColor READ backgroundColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor surfaceColor READ surfaceColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor surfaceAltColor READ surfaceAltColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor sidebarColor READ sidebarColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor headerColor READ headerColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor tableHeaderColor READ tableHeaderColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor borderColor READ borderColor NOTIFY colorsChanged)

    Q_PROPERTY(QColor textColor READ textColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor secondaryTextColor READ secondaryTextColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor mutedTextColor READ mutedTextColor NOTIFY colorsChanged)

    Q_PROPERTY(QColor accentColor READ accentColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor accentSoftColor READ accentSoftColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor errorColor READ errorColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor successColor READ successColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor warningColor READ warningColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor infoColor READ infoColor NOTIFY colorsChanged)

    Q_PROPERTY(QColor chartLabelColor READ chartLabelColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor chartGridColor READ chartGridColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor chartAxisColor READ chartAxisColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor chartPlotAreaColor READ chartPlotAreaColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor chartLineRed READ chartLineRed NOTIFY colorsChanged)
    Q_PROPERTY(QColor chartLineGreen READ chartLineGreen NOTIFY colorsChanged)
    Q_PROPERTY(QColor chartLineBlue READ chartLineBlue NOTIFY colorsChanged)
    Q_PROPERTY(QColor chartLineOrange READ chartLineOrange NOTIFY colorsChanged)

    Q_PROPERTY(QColor selectionColor READ selectionColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor selectedTextColor READ selectedTextColor NOTIFY colorsChanged)

    Q_PROPERTY(QColor flowBoxColor READ flowBoxColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor flowStartColor READ flowStartColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor flowDecisionColor READ flowDecisionColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor flowSuccessColor READ flowSuccessColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor flowFailureColor READ flowFailureColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor flowConnectorColor READ flowConnectorColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor flowTextColor READ flowTextColor NOTIFY colorsChanged)

    Q_PROPERTY(QColor bitSignColor READ bitSignColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor bitExponentColor READ bitExponentColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor bitMantissaColor READ bitMantissaColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor bitBorderColor READ bitBorderColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor bitCellTextColor READ bitCellTextColor NOTIFY colorsChanged)

    QString theme() const;
    Q_INVOKABLE void setTheme(const QString &value);

    const QColor &backgroundColor() const { return m_background; }
    const QColor &surfaceColor() const { return m_surface; }
    const QColor &surfaceAltColor() const { return m_surfaceAlt; }
    const QColor &sidebarColor() const { return m_sidebar; }
    const QColor &headerColor() const { return m_header; }
    const QColor &tableHeaderColor() const { return m_tableHeader; }
    const QColor &borderColor() const { return m_border; }
    const QColor &textColor() const { return m_text; }
    const QColor &secondaryTextColor() const { return m_secondaryText; }
    const QColor &mutedTextColor() const { return m_mutedText; }
    const QColor &accentColor() const { return m_accent; }
    const QColor &accentSoftColor() const { return m_accentSoft; }
    const QColor &errorColor() const { return m_error; }
    const QColor &successColor() const { return m_success; }
    const QColor &warningColor() const { return m_warning; }
    const QColor &infoColor() const { return m_info; }
    const QColor &chartLabelColor() const { return m_chartLabel; }
    const QColor &chartGridColor() const { return m_chartGrid; }
    const QColor &chartAxisColor() const { return m_chartAxis; }
    const QColor &chartPlotAreaColor() const { return m_chartPlotArea; }
    const QColor &chartLineRed() const { return m_chartRed; }
    const QColor &chartLineGreen() const { return m_chartGreen; }
    const QColor &chartLineBlue() const { return m_chartBlue; }
    const QColor &chartLineOrange() const { return m_chartOrange; }
    const QColor &selectionColor() const { return m_selection; }
    const QColor &selectedTextColor() const { return m_selectedText; }
    const QColor &flowBoxColor() const { return m_flowBox; }
    const QColor &flowStartColor() const { return m_flowStart; }
    const QColor &flowDecisionColor() const { return m_flowDecision; }
    const QColor &flowSuccessColor() const { return m_flowSuccess; }
    const QColor &flowFailureColor() const { return m_flowFailure; }
    const QColor &flowConnectorColor() const { return m_flowConnector; }
    const QColor &flowTextColor() const { return m_flowText; }
    const QColor &bitSignColor() const { return m_bitSign; }
    const QColor &bitExponentColor() const { return m_bitExponent; }
    const QColor &bitMantissaColor() const { return m_bitMantissa; }
    const QColor &bitBorderColor() const { return m_bitBorder; }
    const QColor &bitCellTextColor() const { return m_bitCellText; }

signals:
    void themeChanged();
    void colorsChanged();

private:
    struct Palette {
        QColor background;
        QColor surface;
        QColor surfaceAlt;
        QColor sidebar;
        QColor header;
        QColor tableHeader;
        QColor border;
        QColor text;
        QColor secondaryText;
        QColor mutedText;
        QColor accent;
        QColor accentSoft;
        QColor error;
        QColor success;
        QColor warning;
        QColor info;
        QColor chartLabel;
        QColor chartGrid;
        QColor chartAxis;
        QColor chartPlotArea;
        QColor chartRed;
        QColor chartGreen;
        QColor chartBlue;
        QColor chartOrange;
        QColor selection;
        QColor selectedText;
        QColor flowBox;
        QColor flowStart;
        QColor flowDecision;
        QColor flowSuccess;
        QColor flowFailure;
        QColor flowConnector;
        QColor flowText;
        QColor bitSign;
        QColor bitExponent;
        QColor bitMantissa;
        QColor bitBorder;
        QColor bitCellText;
    };

    static Palette darkPalette();
    static Palette lightPalette();
    void applyPalette(const Palette &palette);

    QString m_theme = QStringLiteral("dark");
    QColor m_background;
    QColor m_surface;
    QColor m_surfaceAlt;
    QColor m_sidebar;
    QColor m_header;
    QColor m_tableHeader;
    QColor m_border;
    QColor m_text;
    QColor m_secondaryText;
    QColor m_mutedText;
    QColor m_accent;
    QColor m_accentSoft;
    QColor m_error;
    QColor m_success;
    QColor m_warning;
    QColor m_info;
    QColor m_chartLabel;
    QColor m_chartGrid;
    QColor m_chartAxis;
    QColor m_chartPlotArea;
    QColor m_chartRed;
    QColor m_chartGreen;
    QColor m_chartBlue;
    QColor m_chartOrange;
    QColor m_selection;
    QColor m_selectedText;
    QColor m_flowBox;
    QColor m_flowStart;
    QColor m_flowDecision;
    QColor m_flowSuccess;
    QColor m_flowFailure;
    QColor m_flowConnector;
    QColor m_flowText;
    QColor m_bitSign;
    QColor m_bitExponent;
    QColor m_bitMantissa;
    QColor m_bitBorder;
    QColor m_bitCellText;
};
