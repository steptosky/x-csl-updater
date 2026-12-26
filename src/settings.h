// SPDX-License-Identifier: MPL-2.0

#ifndef SETTINGS_H
#define SETTINGS_H

#include <QtWidgets>

namespace Ui {
    class Settings;
}

class Settings : public QDialog {
    Q_OBJECT
public:
    Settings(QWidget *parent = 0);
    ~Settings();
    void LoadSettings();

protected:
    void changeEvent(QEvent *e) override;

private:
    Ui::Settings *m_ui;
    QTranslator mTranslator;
    QString mDefaultStyle;
    const QString mDefaultStyleSheet;

    void applySettings();
    void applyAppearance(QSettings &settings);
    void setupTranslator();
    void setCustomQssPath(const QString &path);
};

#endif // SETTINGS_H
