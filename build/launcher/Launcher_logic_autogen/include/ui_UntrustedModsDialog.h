/********************************************************************************
** Form generated from reading UI file 'UntrustedModsDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_UNTRUSTEDMODSDIALOG_H
#define UI_UNTRUSTEDMODSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_UntrustedModsDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *labelAbove;
    QListWidget *modList;
    QLabel *labelBelow;
    QCheckBox *confirmCheckbox;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *UntrustedModsDialog)
    {
        if (UntrustedModsDialog->objectName().isEmpty())
            UntrustedModsDialog->setObjectName("UntrustedModsDialog");
        UntrustedModsDialog->resize(635, 269);
        verticalLayout = new QVBoxLayout(UntrustedModsDialog);
        verticalLayout->setObjectName("verticalLayout");
        labelAbove = new QLabel(UntrustedModsDialog);
        labelAbove->setObjectName("labelAbove");

        verticalLayout->addWidget(labelAbove);

        modList = new QListWidget(UntrustedModsDialog);
        modList->setObjectName("modList");

        verticalLayout->addWidget(modList);

        labelBelow = new QLabel(UntrustedModsDialog);
        labelBelow->setObjectName("labelBelow");

        verticalLayout->addWidget(labelBelow);

        confirmCheckbox = new QCheckBox(UntrustedModsDialog);
        confirmCheckbox->setObjectName("confirmCheckbox");

        verticalLayout->addWidget(confirmCheckbox);

        buttonBox = new QDialogButtonBox(UntrustedModsDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(UntrustedModsDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, UntrustedModsDialog, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, UntrustedModsDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(UntrustedModsDialog);
    } // setupUi

    void retranslateUi(QDialog *UntrustedModsDialog)
    {
        UntrustedModsDialog->setWindowTitle(QCoreApplication::translate("UntrustedModsDialog", "Easy There!", nullptr));
        labelAbove->setText(QCoreApplication::translate("UntrustedModsDialog", "<html><head/><body><p>The modpack you are installing includes mods which are not hosted on Modrinth or CurseForge:</p></body></html>", nullptr));
        labelBelow->setText(QCoreApplication::translate("UntrustedModsDialog", "<html><head/><body><p><b>Malicious mods are often distributed through links sent on platforms such as Discord.</b></p><p>We strongly recommend only importing modpacks from trusted sources.</p></body></html>", nullptr));
        confirmCheckbox->setText(QCoreApplication::translate("UntrustedModsDialog", "I trust this modpack and wish to proceed regardless", nullptr));
    } // retranslateUi

};

namespace Ui {
    class UntrustedModsDialog: public Ui_UntrustedModsDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_UNTRUSTEDMODSDIALOG_H
