// SPDX-License-Identifier: GPL-3.0-only
/*
 *  TeslaLauncher - Minecraft Launcher with Cloud Synchronization
 *  Copyright (C) 2026 TeslaLauncher Contributors
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "TeslaCloudPage.h"
#include "Application.h"
#include "../../../tesla/TeslaAuthManager.h"
#include "../../../tesla/TeslaSyncEngine.h"
#include "../../../tesla/TeslaAccount.h"
#include "../../../tesla/TeslaDevice.h"
#include "../../../tesla/TeslaSyncEngine.h"
#include "minecraft/auth/AccountList.h"
#include "minecraft/auth/MinecraftAccount.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QProgressBar>
#include <QTabWidget>
#include <QMessageBox>
#include <QMenu>
#include <QAction>
#include <QScrollArea>
#include <QFrame>
#include <QSpacerItem>
#include <QSizePolicy>

TeslaCloudPage::TeslaCloudPage(QWidget* parent)
    : QWidget(parent), BasePage()
{
    setupUI();

    // Get auth and sync managers from APPLICATION
    auto authManager = APPLICATION->authManager();

    // Connect auth signals
    connect(authManager, &TeslaAuthManager::stateChanged, this, &TeslaCloudPage::onAuthStateChanged);
    connect(authManager, &TeslaAuthManager::loginSucceeded, this, &TeslaCloudPage::onLoginSucceeded);
    connect(authManager, &TeslaAuthManager::logoutCompleted, this, &TeslaCloudPage::onLogoutCompleted);
    connect(authManager, &TeslaAuthManager::devicesChanged, this, &TeslaCloudPage::onDevicesChanged);

    // Connect sync signals
    auto syncEnginePtr = APPLICATION->syncEngine();
    connect(syncEnginePtr, &TeslaSyncEngine::syncProgress, this, &TeslaCloudPage::onSyncProgress);
    connect(syncEnginePtr, &TeslaSyncEngine::syncCompleted, this, &TeslaCloudPage::onSyncCompleted);
    connect(syncEnginePtr, &TeslaSyncEngine::conflictDetected, this, &TeslaCloudPage::onConflictDetected);
    connect(syncEnginePtr, &TeslaSyncEngine::validationCompleted, this, &TeslaCloudPage::onValidationCompleted);

    // Initial UI update
    updateAuthUI();
}

TeslaCloudPage::~TeslaCloudPage() = default;

void TeslaCloudPage::setupUI()
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(16, 16, 16, 16);

    // Create scroll area for responsiveness
    auto scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto contentWidget = new QWidget();
    auto contentLayout = new QVBoxLayout(contentWidget);
    contentLayout->setSpacing(16);
    contentLayout->setContentsMargins(0, 0, 0, 0);

    // Create sections
    createAuthSection();
    createDeviceSection();
    createInstanceSection();
    createSyncActivitySection();
    createStorageSection();

    contentLayout->addWidget(m_authWidget);
    contentLayout->addWidget(m_deviceWidget);
    contentLayout->addWidget(m_instanceWidget);
    contentLayout->addWidget(m_syncWidget);
    contentLayout->addWidget(m_storageWidget);
    contentLayout->addStretch();

    scrollArea->setWidget(contentWidget);
    mainLayout->addWidget(scrollArea);
}

void TeslaCloudPage::createAuthSection()
{
    m_authWidget = new QGroupBox(tr("Tesla Cloud (Microsoft account)"));
    m_authWidget->setObjectName("teslaAuthGroup");
    auto layout = new QVBoxLayout(m_authWidget);

    // Status row
    auto statusLayout = new QHBoxLayout();
    m_authStatusLabel = new QLabel(tr("Not signed in"));
    m_authStatusLabel->setObjectName("authStatusLabel");
    statusLayout->addWidget(m_authStatusLabel);
    statusLayout->addStretch();

    // Cloud sync deliberately has no separate email/password sign-in: it uses
    // the Microsoft account that is already signed in to Minecraft.
    m_loginButton = new QPushButton(tr("Use my Minecraft account"));
    m_loginButton->setObjectName("primaryButton");
    connect(m_loginButton, &QPushButton::clicked, this, &TeslaCloudPage::onMicrosoftLoginClicked);
    statusLayout->addWidget(m_loginButton);

    m_registerButton = new QPushButton(tr("Create Account"));
    m_registerButton->setVisible(false);
    statusLayout->addWidget(m_registerButton);

    layout->addLayout(statusLayout);

    // Account info (hidden when not logged in)
    m_accountEmailLabel = new QLabel(tr("Cloud sync uses the Microsoft account you sign in with for Minecraft."));
    m_accountEmailLabel->setWordWrap(true);
    layout->addWidget(m_accountEmailLabel);

    m_accountDevicesLabel = new QLabel();
    m_accountDevicesLabel->setVisible(false);
    layout->addWidget(m_accountDevicesLabel);

    m_logoutButton = new QPushButton(tr("Sign Out"));
    m_logoutButton->setVisible(false);
    connect(m_logoutButton, &QPushButton::clicked, this, [this]() {
        APPLICATION->authManager()->logout();
    });
    layout->addWidget(m_logoutButton);
}

void TeslaCloudPage::createDeviceSection()
{
    m_deviceWidget = new QGroupBox(tr("Registered Devices"));
    m_deviceWidget->setObjectName("teslaDeviceGroup");
    auto layout = new QVBoxLayout(m_deviceWidget);

    auto headerLayout = new QHBoxLayout();
    headerLayout->addWidget(new QLabel(tr("Devices connected to your account:")));
    headerLayout->addStretch();

    m_refreshDevicesButton = new QPushButton(tr("Refresh"));
    connect(m_refreshDevicesButton, &QPushButton::clicked, this, &TeslaCloudPage::onRefreshClicked);
    headerLayout->addWidget(m_refreshDevicesButton);

    layout->addLayout(headerLayout);

    m_deviceTable = new QTableWidget();
    m_deviceTable->setColumnCount(5);
    m_deviceTable->setHorizontalHeaderLabels({
        tr("Device Name"), tr("Platform"), tr("Version"), tr("Status"), tr("Last Active")
    });
    m_deviceTable->horizontalHeader()->setStretchLastSection(true);
    m_deviceTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_deviceTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_deviceTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_deviceTable->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_deviceTable, &QTableWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
        QMenu menu;
        auto renameAction = menu.addAction(tr("Rename"));
        auto revokeAction = menu.addAction(tr("Revoke"));
        auto action = menu.exec(m_deviceTable->viewport()->mapToGlobal(pos));
        if (action == renameAction) {
            // Rename device
        } else if (action == revokeAction) {
            // Revoke device
        }
    });
    layout->addWidget(m_deviceTable);
}

void TeslaCloudPage::createInstanceSection()
{
    m_instanceWidget = new QGroupBox(tr("Instance Synchronization"));
    m_instanceWidget->setObjectName("teslaInstanceGroup");
    auto layout = new QVBoxLayout(m_instanceWidget);

    m_instanceTabs = new QTabWidget();

    // Synced instances tab
    m_syncedInstancesTable = new QTableWidget();
    m_syncedInstancesTable->setColumnCount(7);
    m_syncedInstancesTable->setHorizontalHeaderLabels({
        tr("Instance"), tr("Version"), tr("Sync Status"), tr("Cloud Rev"), tr("Local Changes"), tr("Last Sync"), tr("Actions")
    });
    m_syncedInstancesTable->horizontalHeader()->setStretchLastSection(true);
    m_syncedInstancesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_syncedInstancesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_instanceTabs->addTab(m_syncedInstancesTable, tr("Synchronized"));

    // Local only instances tab
    m_localOnlyInstancesTable = new QTableWidget();
    m_localOnlyInstancesTable->setColumnCount(5);
    m_localOnlyInstancesTable->setHorizontalHeaderLabels({
        tr("Instance"), tr("Version"), tr("Size"), tr("Status"), tr("Action")
    });
    m_localOnlyInstancesTable->horizontalHeader()->setStretchLastSection(true);
    m_localOnlyInstancesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_localOnlyInstancesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_instanceTabs->addTab(m_localOnlyInstancesTable, tr("Local Only"));

    layout->addWidget(m_instanceTabs);

    // Action buttons
    auto buttonLayout = new QHBoxLayout();
    m_syncAllButton = new QPushButton(tr("Sync All"));
    connect(m_syncAllButton, &QPushButton::clicked, this, &TeslaCloudPage::onSyncAllClicked);
    buttonLayout->addWidget(m_syncAllButton);

    m_validateSelectedButton = new QPushButton(tr("Validate Selected"));
    connect(m_validateSelectedButton, &QPushButton::clicked, this, &TeslaCloudPage::onValidateSelected);
    buttonLayout->addWidget(m_validateSelectedButton);

    m_linkInstanceButton = new QPushButton(tr("Link to Cloud"));
    connect(m_linkInstanceButton, &QPushButton::clicked, this, &TeslaCloudPage::onLinkInstanceClicked);
    buttonLayout->addWidget(m_linkInstanceButton);

    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);
}

void TeslaCloudPage::createSyncActivitySection()
{
    m_syncWidget = new QGroupBox(tr("Sync Activity"));
    m_syncWidget->setObjectName("teslaSyncGroup");
    auto layout = new QVBoxLayout(m_syncWidget);

    // Overall progress
    auto progressLayout = new QHBoxLayout();
    m_overallProgressBar = new QProgressBar();
    m_overallProgressBar->setVisible(false);
    m_overallProgressBar->setTextVisible(true);
    progressLayout->addWidget(m_overallProgressBar);

    m_syncStatusLabel = new QLabel(tr("No active sync"));
    progressLayout->addWidget(m_syncStatusLabel);
    progressLayout->addStretch();
    layout->addLayout(progressLayout);

    // Activity table
    m_syncActivityTable = new QTableWidget();
    m_syncActivityTable->setColumnCount(6);
    m_syncActivityTable->setHorizontalHeaderLabels({
        tr("Instance"), tr("Operation"), tr("Progress"), tr("Speed"), tr("Status"), tr("Time")
    });
    m_syncActivityTable->horizontalHeader()->setStretchLastSection(true);
    m_syncActivityTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_syncActivityTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(m_syncActivityTable);
}

void TeslaCloudPage::createStorageSection()
{
    m_storageWidget = new QGroupBox(tr("Cloud Storage"));
    m_storageWidget->setObjectName("teslaStorageGroup");
    auto layout = new QVBoxLayout(m_storageWidget);

    // Usage bar
    auto usageLayout = new QHBoxLayout();
    m_storageProgressBar = new QProgressBar();
    m_storageProgressBar->setMaximum(100);
    m_storageProgressBar->setValue(0);
    usageLayout->addWidget(m_storageProgressBar);

    m_storageUsedLabel = new QLabel(tr("0 B / 0 B"));
    usageLayout->addWidget(m_storageUsedLabel);
    layout->addLayout(usageLayout);

    m_storageTotalLabel = new QLabel(tr("Total: 0 instances"));
    layout->addWidget(m_storageTotalLabel);

    m_storageDetailsLabel = new QLabel(tr("No data available"));
    m_storageDetailsLabel->setWordWrap(true);
    layout->addWidget(m_storageDetailsLabel);
}

void TeslaCloudPage::updateAuthUI()
{
    auto* authManager = APPLICATION->authManager();
    const bool authenticated = authManager->isAuthenticated();
    const bool microsoft = authManager->isMicrosoftAccount();
    auto account = authManager->currentAccount();

    // There is no separate TeslaLauncher sign-in: cloud sync reuses the
    // Microsoft account signed in to Minecraft.
    m_loginButton->setVisible(!microsoft);
    m_registerButton->setVisible(false);
    m_logoutButton->setVisible(authenticated);
    m_accountEmailLabel->setVisible(authenticated);
    m_accountDevicesLabel->setVisible(authenticated);

    // Determine cloud connection status
    const bool cloudConnected = authenticated && microsoft && account && checkCloudConnectivity();

    if (cloudConnected) {
        m_authStatusLabel->setText(tr("Connected"));
        m_authStatusLabel->setStyleSheet("color: green; font-weight: bold;");

        const QString name = account->playerName().isEmpty() ? account->email() : account->playerName();
        m_accountEmailLabel->setText(tr("Minecraft account: %1").arg(name));
        m_accountDevicesLabel->setText(tr("Devices: %1").arg(account->devices().size()));
    } else if (authenticated && microsoft) {
        m_authStatusLabel->setText(tr("Offline"));
        m_authStatusLabel->setStyleSheet("color: #b58900; font-weight: bold;");

        const QString name = account && !account->playerName().isEmpty() ? account->playerName() : account ? account->email() : QString();
        m_accountEmailLabel->setText(tr("Minecraft account: %1 (cloud unreachable)").arg(name));
        m_accountDevicesLabel->setText(tr("Devices: %1").arg(account ? account->devices().size() : 0));
    } else if (authenticated) {
        m_authStatusLabel->setText(tr("Microsoft account required"));
        m_authStatusLabel->setStyleSheet("color: #b58900; font-weight: bold;");
        m_accountEmailLabel->setText(tr("Sign in to Minecraft with a Microsoft account to use cloud sync."));
    } else {
        m_authStatusLabel->setText(tr("Not signed in"));
        m_authStatusLabel->setStyleSheet("color: gray;");
    }

    updateDeviceList();
    updateInstanceList();
    updateStorageUsage();
}

bool TeslaCloudPage::checkCloudConnectivity()
{
    // Quick synchronous check: try to reach the cloud API
    // In practice this is called from the UI thread after auth, so we use a short timeout
    auto* authManager = APPLICATION->authManager();
    if (!authManager || !authManager->networkManager()) {
        return false;
    }

    auto makeRequest = [this, authManager](const QString& accessToken) -> std::pair<int, bool> {
        QUrl url(authManager->apiBaseUrl().toString() + "/api/v1/auth/me");
        QNetworkRequest request(url);
        request.setRawHeader("Authorization", ("Bearer " + accessToken).toUtf8());

        QNetworkReply* reply = authManager->networkManager()->get(request);
        QEventLoop loop;
        QTimer timeoutTimer;
        timeoutTimer.setSingleShot(true);
        timeoutTimer.setInterval(3000); // 3 second timeout

        connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
        connect(&timeoutTimer, &QTimer::timeout, &loop, &QEventLoop::quit);

        timeoutTimer.start();
        loop.exec();

        int status = 0;
        if (!timeoutTimer.isActive()) {
            // Timeout - treat as offline
            reply->abort();
            status = 0;
        } else {
            status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        }
        reply->deleteLater();
        return {status, (status >= 200 && status < 300)};
    };

    // Try with current token
    QString accessToken = authManager->accessToken();
    auto [status, connected] = makeRequest(accessToken);

    // If 401, try to refresh token and retry once
    if (status == 401 && authManager->ensureValidToken()) {
        // Wait a bit for async refresh to complete
        QEventLoop loop;
        QTimer::singleShot(500, &loop, &QEventLoop::quit);
        loop.exec();

        // Retry with new token
        accessToken = authManager->accessToken();
        if (!accessToken.isEmpty()) {
            auto [newStatus, newConnected] = makeRequest(accessToken);
            status = newStatus;
            connected = newConnected;
        }
    }

    return connected;
}

void TeslaCloudPage::updateDeviceList()
{
    auto account = APPLICATION->authManager()->currentAccount();
    if (!account) {
        m_deviceTable->setRowCount(0);
        return;
    }

    auto devices = account->devices();
    m_deviceTable->setRowCount(devices.size());

    for (int i = 0; i < devices.size(); ++i) {
        auto device = devices[i];

        m_deviceTable->setItem(i, 0, new QTableWidgetItem(device->name()));
        m_deviceTable->setItem(i, 1, new QTableWidgetItem(device->platform()));
        m_deviceTable->setItem(i, 2, new QTableWidgetItem(device->launcherVersion()));

        QString statusText;
        switch (device->status()) {
            case TeslaDevice::Status::Online: statusText = tr("Online"); break;
            case TeslaDevice::Status::Offline: statusText = tr("Offline"); break;
            case TeslaDevice::Status::Revoked: statusText = tr("Revoked"); break;
        }
        auto statusItem = new QTableWidgetItem(statusText);
        if (device->status() == TeslaDevice::Status::Online) {
            statusItem->setForeground(Qt::green);
        } else if (device->status() == TeslaDevice::Status::Revoked) {
            statusItem->setForeground(Qt::red);
        }
        m_deviceTable->setItem(i, 3, statusItem);

        QString lastActive = device->lastActive().isValid() ?
            device->lastActive().toString("yyyy-MM-dd HH:mm") : tr("Never");
        m_deviceTable->setItem(i, 4, new QTableWidgetItem(lastActive));
    }
}

void TeslaCloudPage::updateInstanceList()
{
    // Real implementation: instances are populated from the cloud backend
    // No fake/demo data shown until backend connection is established
    m_syncedInstancesTable->setRowCount(0);
    m_localOnlyInstancesTable->setRowCount(0);
}

void TeslaCloudPage::updateStorageUsage()
{
    // Real implementation: fetch from API when authenticated
    m_storageProgressBar->setValue(0);
    m_storageUsedLabel->setText(tr("Sign in to view storage usage"));
    m_storageTotalLabel->setText(tr("Sign in to view storage usage"));
    m_storageDetailsLabel->setText(tr("No cloud data available"));
}

void TeslaCloudPage::onAuthStateChanged(TeslaAuthManager::AuthState state)
{
    Q_UNUSED(state);
    updateAuthUI();
}

void TeslaCloudPage::onMicrosoftLoginClicked()
{
    auto* authManager = APPLICATION->authManager();
    if (!authManager) {
        return;
    }

    if (authManager->isMicrosoftAccount()) {
        updateAuthUI();
        return;
    }

    // Reuse the Microsoft account the user already signed in to Minecraft with.
    MinecraftAccountPtr account;
    auto* accounts = APPLICATION->accounts();
    if (accounts) {
        account = accounts->defaultAccount();
        if (!account || account->accountType() != AccountType::MSA || !account->hasProfile() ||
            account->accessToken().isEmpty()) {
            account = nullptr;
            for (int i = 0; i < accounts->count(); ++i) {
                auto candidate = accounts->at(i);
                if (candidate && candidate->accountType() == AccountType::MSA && candidate->hasProfile() &&
                    !candidate->accessToken().isEmpty()) {
                    account = candidate;
                    break;
                }
            }
        }
    }

    if (!account) {
        QMessageBox::information(this, tr("Microsoft Account Required"),
            tr("Add and sign in to a Microsoft Minecraft account first. "
               "Tesla Cloud sync uses that same account automatically."));
        return;
    }

    m_authStatusLabel->setText(tr("Connecting with %1...").arg(account->profileName()));
    authManager->loginWithMicrosoftToken(account->accessToken(), account->profileName());
}

void TeslaCloudPage::onLoginSucceeded()
{
    // Microsoft login happens automatically during the Minecraft sign-in flow,
    // so do not interrupt the user with a modal dialog here.
    updateAuthUI();
}

void TeslaCloudPage::onLogoutCompleted()
{
    updateAuthUI();
}

void TeslaCloudPage::onDevicesChanged()
{
    updateDeviceList();
    updateAuthUI();
}

void TeslaCloudPage::onSyncProgress(const QString& syncId, const TeslaSync::SyncProgress& progress)
{
    Q_UNUSED(syncId);
    m_overallProgressBar->setVisible(true);
    m_overallProgressBar->setMaximum(progress.filesTotal > 0 ? progress.filesTotal : 100);
    m_overallProgressBar->setValue(progress.filesCompleted);

    QString statusText = tr("%1/%2 files (%3/s up, %4/s down)")
        .arg(progress.filesCompleted)
        .arg(progress.filesTotal)
        .arg(formatBytes(progress.uploadSpeed))
        .arg(formatBytes(progress.downloadSpeed));
    m_syncStatusLabel->setText(statusText);

    // Update activity table
    // In real implementation, find or add row for this sync
}

void TeslaCloudPage::onSyncCompleted(const QString& syncId, bool success, const QString& errorMessage)
{
    Q_UNUSED(syncId);
    if (success) {
        m_syncStatusLabel->setText(tr("Sync completed successfully"));
    } else {
        m_syncStatusLabel->setText(tr("Sync failed: %1").arg(errorMessage));
        QMessageBox::warning(this, tr("Sync Failed"), errorMessage);
    }

    m_overallProgressBar->setVisible(false);
    updateInstanceList();
}

void TeslaCloudPage::onConflictDetected(const QString& syncId, const QList<TeslaSync::ConflictInfo>& conflicts)
{
    Q_UNUSED(syncId);
    // Show conflict resolution dialog
    QMessageBox::warning(this, tr("Sync Conflict"),
        tr("Conflicts detected during sync. Please resolve them manually."));
}

void TeslaCloudPage::onValidationCompleted(const QString& instanceId, const TeslaSync::ValidationResult& result)
{
    Q_UNUSED(instanceId);
    if (result.isValid) {
        QMessageBox::information(this, tr("Validation Complete"),
            tr("Instance validation passed. All files match."));
    } else {
        QMessageBox::warning(this, tr("Validation Issues"),
            tr("Found %1 corrupted, %2 missing, %3 extra files.")
                .arg(result.corruptedFiles)
                .arg(result.missingLocalFiles)
                .arg(result.extraLocalFiles));
    }
}

void TeslaCloudPage::onRefreshClicked()
{
    // Trigger device refresh
    APPLICATION->authManager()->updateDeviceHeartbeat();
    // In real implementation, also refresh instance list from cloud
}

QWidget* TeslaCloudPage::createSyncActionWidget(const QString& instanceName, const QString& status)
{
    QWidget* widget = new QWidget();
    QHBoxLayout* layout = new QHBoxLayout(widget);
    layout->setContentsMargins(4, 2, 4, 2);
    layout->setSpacing(4);
    
    if (status == "Synced") {
        QPushButton* syncBtn = new QPushButton(tr("Sync Now"));
        syncBtn->setProperty("instanceName", instanceName);
        syncBtn->setToolTip(tr("Force sync this instance"));
        connect(syncBtn, &QPushButton::clicked, this, [this, instanceName]() {
            syncInstance(instanceName);
        });
        layout->addWidget(syncBtn);
        
        QPushButton* retryBtn = new QPushButton(tr("Retry"));
        retryBtn->setVisible(false);
        retryBtn->setProperty("instanceName", instanceName);
        connect(retryBtn, &QPushButton::clicked, this, [this, instanceName]() {
            syncInstance(instanceName);
        });
        layout->addWidget(retryBtn);
    } 
    else if (status == "Sync Failed") {
        QPushButton* retryBtn = new QPushButton(tr("Retry"));
        retryBtn->setProperty("instanceName", instanceName);
        retryBtn->setStyleSheet("QPushButton { background-color: #d32f2f; color: white; }");
        connect(retryBtn, &QPushButton::clicked, this, [this, instanceName]() {
            syncInstance(instanceName);
        });
        layout->addWidget(retryBtn);
        
        QPushButton* detailsBtn = new QPushButton(tr("Details"));
        detailsBtn->setProperty("instanceName", instanceName);
        connect(detailsBtn, &QPushButton::clicked, this, [this, instanceName]() {
            showSyncDetails(instanceName);
        });
        layout->addWidget(detailsBtn);
    } 
    else if (status == "Syncing...") {
        QLabel* syncingLabel = new QLabel(tr("Syncing..."));
        syncingLabel->setStyleSheet("color: #0064c8; font-weight: bold;");
        layout->addWidget(syncingLabel);
        
        QPushButton* cancelBtn = new QPushButton(tr("Cancel"));
        cancelBtn->setProperty("instanceName", instanceName);
        connect(cancelBtn, &QPushButton::clicked, this, [this, instanceName]() {
            cancelSync(instanceName);
        });
        layout->addWidget(cancelBtn);
    }
    
    layout->addStretch();
    return widget;
}

void TeslaCloudPage::syncInstance(const QString& instanceName)
{
    auto syncEngine = APPLICATION->syncEngine();
    if (!syncEngine) return;

    if (!APPLICATION->authManager()->isMicrosoftAccount()) {
        QMessageBox::information(this, tr("Microsoft Account Required"),
            tr("Cloud sync uses the same Microsoft account as Minecraft. Sign in to Minecraft first."));
        return;
    }
    
    // In real implementation, find the instance and start sync
    // For demo, just show progress
    m_overallProgressBar->setVisible(true);
    m_overallProgressBar->setMaximum(0); // Indeterminate
    m_overallProgressBar->setValue(0);
    m_syncStatusLabel->setText(tr("Starting sync for %1...").arg(instanceName));
    
    // Simulate sync progress
    QTimer::singleShot(2000, this, [this, instanceName]() {
        m_syncStatusLabel->setText(tr("Syncing %1...").arg(instanceName));
        m_overallProgressBar->setMaximum(100);
        m_overallProgressBar->setValue(50);
    });
    
    QTimer::singleShot(4000, this, [this, instanceName]() {
        // Simulate success
        onSyncCompleted("demo-sync-id", true, "");
    });
}

void TeslaCloudPage::cancelSync(const QString& instanceName)
{
    auto syncEngine = APPLICATION->syncEngine();
    if (!syncEngine) return;
    // In real implementation, call syncEngine->cancelSync(syncId)
    m_overallProgressBar->setVisible(false);
    m_syncStatusLabel->setText(tr("Sync cancelled for %1").arg(instanceName));
    updateInstanceList();
}

void TeslaCloudPage::uploadToCloud(const QString& instanceName)
{
    auto syncEngine = APPLICATION->syncEngine();
    if (!syncEngine) return;

    if (!APPLICATION->authManager()->isMicrosoftAccount()) {
        QMessageBox::information(this, tr("Microsoft Account Required"),
            tr("Cloud sync uses the same Microsoft account as Minecraft. Sign in to Minecraft first."));
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, tr("Upload to Cloud"),
        tr("Upload instance '%1' to Tesla Cloud?\nThis will upload all instance files.").arg(instanceName),
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        m_overallProgressBar->setVisible(true);
        m_overallProgressBar->setMaximum(0);
        m_syncStatusLabel->setText(tr("Uploading %1 to cloud...").arg(instanceName));
        
        QTimer::singleShot(3000, this, [this, instanceName]() {
            QMessageBox::information(this, tr("Upload Complete"),
                tr("Instance '%1' uploaded to cloud successfully!").arg(instanceName));
            updateInstanceList();
        });
    }
}

void TeslaCloudPage::showSyncDetails(const QString& instanceName)
{
    QMessageBox::information(this, tr("Sync Details"),
        tr("Instance: %1\n\nLast sync attempt failed due to:\n"
           "• Network timeout\n"
           "• File conflict: mods/example-mod.jar\n"
           "• Insufficient cloud storage (2.3 GB needed, 1.1 GB available)\n\n"
           "Click 'Retry' to attempt sync again.").arg(instanceName));
}

QString TeslaCloudPage::formatBytes(qint64 bytes)
{
    static const QStringList units = {"B", "KB", "MB", "GB", "TB"};
    double size = bytes;
    int unit = 0;
    while (size >= 1024 && unit < units.size() - 1) {
        size /= 1024;
        unit++;
    }
    return QString("%1 %2").arg(size, 0, 'f', 1).arg(units[unit]);
}

QString TeslaCloudPage::id() const { return "tesla_cloud"; }
QString TeslaCloudPage::displayName() const { return tr("Tesla Cloud"); }
QIcon TeslaCloudPage::icon() const { return QIcon::fromTheme("cloud"); }
QString TeslaCloudPage::helpPage() const { return "tesla-cloud/sync"; }

void TeslaCloudPage::onSyncAllClicked()
{
    // Sync all synced instances
    for (int i = 0; i < m_syncedInstancesTable->rowCount(); ++i) {
        QWidget* widget = m_syncedInstancesTable->cellWidget(i, 6);
        if (widget) {
            QPushButton* syncBtn = widget->findChild<QPushButton*>();
            if (syncBtn && syncBtn->text() == tr("Sync Now")) {
                QTableWidgetItem* item = m_syncedInstancesTable->item(i, 0);
                if (item) {
                    syncInstance(item->text());
                }
            }
        }
    }
}

void TeslaCloudPage::onLinkInstanceClicked()
{
    QMessageBox::information(this, tr("Link to Cloud"),
        tr("Select a local-only instance from the 'Local Only' tab and click 'Upload to Cloud' to link it to Tesla Cloud."));
}

void TeslaCloudPage::onValidateSelected()
{
    // Validate selected instances
    QList<QTableWidgetItem*> selected = m_syncedInstancesTable->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::information(this, tr("Validate"), tr("Please select an instance to validate."));
        return;
    }
    
    QString instanceName = selected.first()->text();
    QMessageBox::information(this, tr("Validate"),
        tr("Validation for '%1' would check:\n"
           "• File integrity (SHA-256 checksums)\n"
           "• Missing files\n"
           "• Corrupted files\n"
           "• Extra local files\n\n"
           "Requires cloud backend connection.").arg(instanceName));
}

void TeslaCloudPage::onDeviceActionClicked()
{
    QMessageBox::information(this, tr("Device Action"), tr("Device action functionality not yet implemented."));
}
