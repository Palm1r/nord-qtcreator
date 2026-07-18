// Copyright (C) 2026 Petr Mironychev
// SPDX-License-Identifier: MIT

#include "nord_manifest.h"
#include "nordqtcreatortr.h"

#include <coreplugin/coreconstants.h>
#include <coreplugin/icore.h>

#include <extensionsystem/iplugin.h>

#include <utils/filepath.h>
#include <utils/fileutils.h>
#include <utils/infobar.h>
#include <utils/qtcsettings.h>

using namespace Core;
using namespace Utils;

namespace NordQtCreator::Internal {

const char kInstallNoticeShownKey[] = "NordQtCreator/InstallNoticeShown";
const char kInstallNoticeInfoBarId[] = "NordQtCreator.Installed";

class NordQtCreatorPlugin final : public ExtensionSystem::IPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "org.qt-project.Qt.QtCreatorPlugin" FILE "NordQtCreator.json")

public:
    void initialize() final
    {
        installThemeFiles();
        registerDefaultColorScheme();
        maybeShowInstallNotice();
    }

private:
    void installThemeFiles()
    {
        const auto install = [](const char *resource, const FilePath &targetDir) {
            if (!targetDir.exists())
                targetDir.createDir();
            const FilePath source = FilePath::fromString(":/" + QLatin1String(resource));
            FileUtils::copyIfDifferent(source, targetDir.pathAppended(source.fileName()));
        };

        const FilePath themesDir = ICore::userResourcePath("themes");
        for (const ThemeVariant &variant : kThemeVariants)
            install(variant.themeFile, themesDir);

        const FilePath stylesDir = ICore::userResourcePath("styles");
        for (const char *schemeFile : kSchemeFiles)
            install(schemeFile, stylesDir);
    }

    void registerDefaultColorScheme()
    {
        QtcSettings *settings = ICore::settings();
        const Key schemesKey("TextEditor/ColorSchemes");
        QVariantMap schemeFileNames = settings->value(schemesKey).toMap();

        const FilePath stylesDir = ICore::userResourcePath("styles");
        bool changed = false;
        for (const ThemeVariant &variant : kThemeVariants) {
            const QString themeId = QLatin1String(variant.themeId);
            if (!schemeFileNames.contains(themeId)) {
                schemeFileNames.insert(themeId,
                                       stylesDir.pathAppended(QLatin1String(variant.schemeFile))
                                           .toSettings());
                changed = true;
            }
        }
        if (changed)
            settings->setValue(schemesKey, schemeFileNames);
    }


    void maybeShowInstallNotice()
    {
        QtcSettings *settings = ICore::settings();
        if (settings->value(kInstallNoticeShownKey, false).toBool())
            return;
        settings->setValue(kInstallNoticeShownKey, true);

        InfoBarEntry notice(kInstallNoticeInfoBarId,
                            Tr::tr("The Nord themes and editor color schemes have been "
                                   "installed. To enable them, select one of the Nord themes "
                                   "in Preferences > Environment > Interface."));
        notice.addCustomButton(Tr::tr("Open Preferences"), [] {
            ICore::showSettings(Core::Constants::SETTINGS_ID_INTERFACE);
        });
        ICore::infoBar()->addInfo(notice);
    }
};

} // namespace NordQtCreator::Internal

#include <nordqtcreator.moc>
