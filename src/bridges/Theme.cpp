#include "Theme.h"

#include "SettingsService.h"

namespace {

QColor color(const char *value)
{
    return QColor(QString::fromLatin1(value));
}

} // namespace

Theme::Theme(QObject *parent)
    : QObject(parent)
{
    const SettingsService *settings = SettingsService::instance();
    m_theme = settings && settings->theme() == QStringLiteral("light")
                  ? QStringLiteral("light")
                  : QStringLiteral("dark");
    applyPalette(m_theme == QStringLiteral("light") ? lightPalette() : darkPalette());

    if (settings) {
        connect(settings, &SettingsService::themeChanged, this, [this]() {
            const SettingsService *current = SettingsService::instance();
            setTheme(current ? current->theme() : QStringLiteral("dark"));
        });
    }
}

QString Theme::theme() const
{
    return m_theme;
}

void Theme::setTheme(const QString &value)
{
    const QString next = value.trimmed().toLower() == QStringLiteral("light")
                             ? QStringLiteral("light")
                             : QStringLiteral("dark");
    if (m_theme == next) {
        return;
    }
    m_theme = next;
    applyPalette(next == QStringLiteral("light") ? lightPalette() : darkPalette());
    emit themeChanged();
    emit colorsChanged();
}

Theme::Palette Theme::darkPalette()
{
    Palette p;
    p.background = color("#1e1f22");
    p.surface = color("#27292e");
    p.surfaceAlt = color("#2b2d33");
    p.sidebar = color("#26282d");
    p.header = color("#33363d");
    p.tableHeader = color("#33363d");
    p.border = color("#3a3d44");
    p.text = color("#e0e0e0");
    p.secondaryText = color("#9e9e9e");
    p.mutedText = color("#bdbdbd");
    p.accent = color("#42a5f5");
    p.accentSoft = color("#8042a5f5");
    p.error = color("#e57373");
    p.success = color("#a5d6a7");
    p.warning = color("#ffcc80");
    p.info = color("#4fc3f7");
    p.chartLabel = color("#dddddd");
    p.chartGrid = color("#3a3d44");
    p.chartAxis = color("#6a707c");
    p.chartPlotArea = color("#24262b");
    p.chartRed = color("#ef5350");
    p.chartGreen = color("#66bb6a");
    p.chartBlue = color("#42a5f5");
    p.chartOrange = color("#ffb74d");
    p.selection = color("#1565c0");
    p.selectedText = color("#ffffff");
    p.flowBox = color("#37474f");
    p.flowStart = color("#455a64");
    p.flowDecision = color("#6d4c41");
    p.flowSuccess = color("#2e7d32");
    p.flowFailure = color("#c62828");
    p.flowConnector = color("#78909c");
    p.flowText = color("#ffffff");
    p.bitSign = color("#5d2e2e");
    p.bitExponent = color("#2c4a34");
    p.bitMantissa = color("#294056");
    p.bitBorder = color("#4a4e57");
    p.bitCellText = color("#f5f5f5");
    return p;
}

Theme::Palette Theme::lightPalette()
{
    Palette p;
    p.background = color("#f3f4f6");
    p.surface = color("#ffffff");
    p.surfaceAlt = color("#f0f2f7");
    p.sidebar = color("#e8ebf2");
    p.header = color("#dfe4ee");
    p.tableHeader = color("#e5e9f2");
    p.border = color("#c3cad8");
    p.text = color("#1b2230");
    p.secondaryText = color("#566073");
    p.mutedText = color("#4d5668");
    p.accent = color("#1565c0");
    p.accentSoft = color("#661565c0");
    p.error = color("#b3261e");
    p.success = color("#1b7a3d");
    p.warning = color("#a85c00");
    p.info = color("#0277bd");
    p.chartLabel = color("#333c4d");
    p.chartGrid = color("#d6dbe6");
    p.chartAxis = color("#7a8599");
    p.chartPlotArea = color("#fafbfe");
    p.chartRed = color("#c62828");
    p.chartGreen = color("#2e7d32");
    p.chartBlue = color("#1565c0");
    p.chartOrange = color("#b26a00");
    p.selection = color("#bbdefb");
    p.selectedText = color("#10243b");
    p.flowBox = color("#546e7a");
    p.flowStart = color("#607d8b");
    p.flowDecision = color("#8d6e63");
    p.flowSuccess = color("#2e7d32");
    p.flowFailure = color("#c62828");
    p.flowConnector = color("#78909c");
    p.flowText = color("#ffffff");
    p.bitSign = color("#f4c7c3");
    p.bitExponent = color("#c7ead1");
    p.bitMantissa = color("#c9dcf2");
    p.bitBorder = color("#b0b8c8");
    p.bitCellText = color("#1b2230");
    return p;
}

void Theme::applyPalette(const Palette &p)
{
    m_background = p.background;
    m_surface = p.surface;
    m_surfaceAlt = p.surfaceAlt;
    m_sidebar = p.sidebar;
    m_header = p.header;
    m_tableHeader = p.tableHeader;
    m_border = p.border;
    m_text = p.text;
    m_secondaryText = p.secondaryText;
    m_mutedText = p.mutedText;
    m_accent = p.accent;
    m_accentSoft = p.accentSoft;
    m_error = p.error;
    m_success = p.success;
    m_warning = p.warning;
    m_info = p.info;
    m_chartLabel = p.chartLabel;
    m_chartGrid = p.chartGrid;
    m_chartAxis = p.chartAxis;
    m_chartPlotArea = p.chartPlotArea;
    m_chartRed = p.chartRed;
    m_chartGreen = p.chartGreen;
    m_chartBlue = p.chartBlue;
    m_chartOrange = p.chartOrange;
    m_selection = p.selection;
    m_selectedText = p.selectedText;
    m_flowBox = p.flowBox;
    m_flowStart = p.flowStart;
    m_flowDecision = p.flowDecision;
    m_flowSuccess = p.flowSuccess;
    m_flowFailure = p.flowFailure;
    m_flowConnector = p.flowConnector;
    m_flowText = p.flowText;
    m_bitSign = p.bitSign;
    m_bitExponent = p.bitExponent;
    m_bitMantissa = p.bitMantissa;
    m_bitBorder = p.bitBorder;
    m_bitCellText = p.bitCellText;
}
