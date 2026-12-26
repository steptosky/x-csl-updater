// SPDX-License-Identifier: MPL-2.0

#include "settings.h"
#include "ui_settings.h"
#include "Definitions.h"

// http://csl-updater.loc/CSL-Package/
static const QString sDefaultServer = "http://x-csl.ru/package/";

static void updateCurrentServer(QSettings &settings) {
    const int active = settings.value("serverActive", 1).toInt();
    const QString key = active >= 2 && active <= 4 ? QString("Server%1").arg(active) : "DefaultServer";
    settings.setValue("curServer", settings.value(key, sDefaultServer));
}

Settings::Settings(QWidget * parent)
    :
    QDialog(parent),
    m_ui(new Ui::Settings),
    mDefaultStyleSheet(qApp->styleSheet()) {
    m_ui->setupUi(this);

    //m_ui->tab_2->setEnabled(false);

    m_ui->CheckGroup->setId(m_ui->checkBox_1, 1);
    m_ui->CheckGroup->setId(m_ui->checkBox_2, 2);
    m_ui->CheckGroup->setId(m_ui->checkBox_3, 3);
    m_ui->CheckGroup->setId(m_ui->checkBox_4, 4);

    // A command-line style sheet wraps the startup style and hides its name.
    if (!mDefaultStyleSheet.isEmpty()) {
        qApp->setStyleSheet({});
    }
    mDefaultStyle = qApp->style()->objectName();
    for (const QString &style : QStyleFactory::keys()) {
        m_ui->comboBoxStyle->addItem(style, style);
    }
    m_ui->comboBoxColorScheme->setItemData(0, "System");
    m_ui->comboBoxColorScheme->setItemData(1, "Light");
    m_ui->comboBoxColorScheme->setItemData(2, "Dark");

    LoadSettings();
    QSettings settings(settingsFileName(), QSettings::IniFormat);
    updateCurrentServer(settings);
    setupTranslator();
    applyAppearance(settings);

    connect(m_ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_ui->applyButton, &QPushButton::clicked, this, &Settings::applySettings);
    connect(m_ui->OkButton, &QPushButton::clicked, this, [this] {
        applySettings();
        accept();
    });

    connect(m_ui->lineCustomQss, &QLineEdit::textEdited, this, [this] {
        m_ui->checkCustomQss->setChecked(false);
    });
    connect(m_ui->ButtonCustomQssClear, &QPushButton::clicked, this, [this] {
        setCustomQssPath({});
    });
    connect(m_ui->ButtonCustomQssBrowse, &QPushButton::clicked, this, [this] {
        const QString path = QFileDialog::getOpenFileName(this, tr("Select a Qt style sheet"),
            m_ui->lineCustomQss->text(), tr("Qt style sheets (*.qss)"));
        if (!path.isEmpty()) {
            setCustomQssPath(QDir::toNativeSeparators(path));
        }
    });
}

Settings::~Settings() {
    delete m_ui;
}

void Settings::setCustomQssPath(const QString &path) {
    m_ui->lineCustomQss->setText(path);
    m_ui->checkCustomQss->setChecked(false);
}

void Settings::setupTranslator() {
    QApplication::removeTranslator(&mTranslator);
    if (m_ui->checkRus->isChecked() && mTranslator.load(translationFileName("ru"))) {
        QApplication::installTranslator(&mTranslator);
    }
}

void Settings::LoadSettings() {
    QSettings settings(settingsFileName(), QSettings::IniFormat);
    m_ui->server1->setText(settings.value("DefaultServer", sDefaultServer).toString());
    m_ui->server2->setText(settings.value("Server2").toString());
    m_ui->server3->setText(settings.value("Server3").toString());
    m_ui->server4->setText(settings.value("Server4").toString());
    auto *server = m_ui->CheckGroup->button(settings.value("serverActive", 1).toInt());
    (server ? server : m_ui->checkBox_1)->setChecked(true);

    const bool russian = settings.value("lang", "en").toString() == "ru";
    (russian ? m_ui->checkRus : m_ui->checkEng)->setChecked(true);

    settings.beginGroup("Appearance");
    const QString style = settings.value("style").toString();
    const int index = m_ui->comboBoxStyle->findData(style, Qt::UserRole, Qt::MatchFixedString);
    if (!style.isEmpty() && index < 0) {
        qWarning() << "Style unavailable, using default:" << style;
        settings.remove("style");
    }
    m_ui->comboBoxStyle->setCurrentIndex(qMax(0, index));
    const int scheme = m_ui->comboBoxColorScheme->findData(settings.value("colorScheme"));
    m_ui->comboBoxColorScheme->setCurrentIndex(qMax(0, scheme));
    m_ui->lineCustomQss->setText(settings.value("qssPath").toString());
    m_ui->checkCustomQss->setChecked(settings.value("qssEnabled", false).toBool());
}

void Settings::applySettings() {
    QSettings settings(settingsFileName(), QSettings::IniFormat);
    const QString lang = m_ui->checkRus->isChecked() ? "ru" : "en";
    if (settings.value("lang").toString() != lang) {
        settings.setValue("lang", lang);
        setupTranslator();
    }

    //servers
    int number = 2;
    for (auto *field : {m_ui->server2, m_ui->server3, m_ui->server4}) {
        QString address = field->text();
        if (!address.isEmpty() && !address.endsWith('/')) {
            address += '/';
            field->setText(address);
        }
        settings.setValue(QString("Server%1").arg(number++), address);
    }
    settings.setValue("serverActive", m_ui->CheckGroup->checkedId());
    updateCurrentServer(settings);

    settings.setValue("Appearance/style", m_ui->comboBoxStyle->currentData().toString());
    settings.setValue("Appearance/colorScheme", m_ui->comboBoxColorScheme->currentData());
    settings.setValue("Appearance/qssPath", m_ui->lineCustomQss->text());
    settings.setValue("Appearance/qssEnabled", m_ui->checkCustomQss->isChecked());
    applyAppearance(settings);
}

void Settings::applyAppearance(QSettings &settings) {
    if (!qApp->styleSheet().isEmpty()) {
        qApp->setStyleSheet({});
    }
    const QString style = m_ui->comboBoxStyle->currentIndex() == 0
        ? mDefaultStyle : m_ui->comboBoxStyle->currentData().toString();
    if (style.compare(qApp->style()->objectName(), Qt::CaseInsensitive) != 0
            && !QApplication::setStyle(style)) {
        qWarning() << "Cannot load style, using default:" << style;
        QApplication::setStyle(mDefaultStyle);
        m_ui->comboBoxStyle->setCurrentIndex(0);
        settings.remove("Appearance/style");
    }

    const QString scheme = m_ui->comboBoxColorScheme->currentData().toString();
    if (scheme == "Light") {
        qApp->styleHints()->setColorScheme(Qt::ColorScheme::Light);
    }
    else if (scheme == "Dark") {
        qApp->styleHints()->setColorScheme(Qt::ColorScheme::Dark);
    }
    else {
        qApp->styleHints()->unsetColorScheme();
    }

    QString sheet = mDefaultStyleSheet;
    if (m_ui->checkCustomQss->isChecked()) {
        const QString path = m_ui->lineCustomQss->text();
        QFile file(path);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            sheet = QString::fromUtf8(file.readAll());
        }
        if (!file.isOpen() || file.error() != QFileDevice::NoError) {
            qWarning() << "Custom style sheet disabled. Cannot read file:" << path << file.errorString();
            m_ui->checkCustomQss->setChecked(false);
            settings.setValue("Appearance/qssEnabled", false);
            sheet = mDefaultStyleSheet;
        }
    }
    qApp->setStyleSheet(sheet);
}

void Settings::changeEvent(QEvent * e) {
    QDialog::changeEvent(e);
    switch (e->type()) {
        case QEvent::LanguageChange:
            m_ui->retranslateUi(this);
            break;
        default:
            break;
    }
}
