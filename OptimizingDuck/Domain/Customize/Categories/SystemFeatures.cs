using System.Collections.ObjectModel;
using System.Globalization;
using Microsoft.Extensions.Logging;
using Microsoft.Win32;
using OptimizingDuck.Common.Extensions;
using OptimizingDuck.Common.Helpers;
using OptimizingDuck.Domain.Abstractions;
using OptimizingDuck.Domain.Attributes;
using OptimizingDuck.Domain.Conditions;
using OptimizingDuck.Domain.Customize.Models;
using OptimizingDuck.Domain.Execution;
using OptimizingDuck.Domain.Optimizations.Models.Services;
using OptimizingDuck.Domain.UI;
using OptimizingDuck.Services.Configuration;
using OptimizingDuck.Services.System.Primitives;
using OptimizingDuck.UI.Pages.Customize.Categories;
using Wpf.Ui.Controls;

namespace OptimizingDuck.Domain.Customize.Categories;

[CustomizeCategory(PageType = typeof(SystemFeatureCategory))]
public class SystemFeatures : LocalizedObject, ICustomizeCategory
{
    private enum Sections
    {
        Input,
        Power,
        Developer,
        Boot,
        Network,
    }

    public string Name => Loc.Instance[$"Customize.{nameof(SystemFeatures)}.Name"];
    public string Description => Loc.Instance[$"Customize.{nameof(SystemFeatures)}.Description"];
    public SymbolRegular Icon { get; init; } = SymbolRegular.WindowSettings20;
    public CustomizeOrder Order { get; init; } = CustomizeOrder.System;
    public ObservableCollection<ICustomizeSetting> Features { get; init; } = [];

    [CustomizeSetting(
        Section = nameof(Sections.Input),
        Icon = SymbolRegular.NumberSymbol24,
        Recommendation = RecommendationState.On
    )]
    public class NumLockOnBoot : BaseCustomizeSetting
    {
        private const string PathDefault = @"HKU\.DEFAULT\Control Panel\Keyboard";
        private const string PathCurrent = @"HKCU\Control Panel\Keyboard";
        private const string ValueName = "InitialKeyboardIndicators";

        protected override IReadOnlyList<string> GetWatchedRegistryPaths() =>
            [PathDefault, PathCurrent];

        public override Task<bool> GetStateAsync()
        {
            return Task.Run(() =>
            {
                bool IsNumLockOn(string path)
                {
                    var raw = RegistryService.Read<object?>(new RegistryItem(path, ValueName));
                    if (raw == null)
                        return false;
                    if (
                        long.TryParse(
                            raw.ToString(),
                            NumberStyles.Integer,
                            CultureInfo.InvariantCulture,
                            out var v
                        )
                    )
                        return (v & 2) == 2;
                    return false;
                }

                return IsNumLockOn(PathDefault) && IsNumLockOn(PathCurrent);
            });
        }

        public override async Task<OpResult> ApplyAsync(object? value, OpCall call)
        {
            var isOn = value is bool b && b;

            var currentRaw = RegistryService.Read<object?>(
                new RegistryItem(PathCurrent, ValueName)
            );
            var defaultRaw = RegistryService.Read<object?>(
                new RegistryItem(PathDefault, ValueName)
            );

            var result = RegistryService.Write(
                call,
                new RegistryItem(
                    PathCurrent,
                    ValueName,
                    SetNumLockBit(currentRaw, isOn),
                    RegistryValueKind.String
                ),
                new RegistryItem(
                    PathDefault,
                    ValueName,
                    SetNumLockBit(defaultRaw, isOn),
                    RegistryValueKind.String
                )
            );

            if (NeedsPostAction && call.Changes.HasConfirmedMutation)
                await ExecutePostActionAsync();

            return result;
        }

        private static string SetNumLockBit(object? raw, bool enabled)
        {
            if (
                !long.TryParse(
                    raw?.ToString(),
                    NumberStyles.Integer,
                    CultureInfo.InvariantCulture,
                    out var value
                )
            )
            {
                value = 0;
            }

            value = enabled ? value | 2 : value & ~2;

            return value.ToString(CultureInfo.InvariantCulture);
        }
    }

    [CustomizeSetting(Section = nameof(Sections.Input), Icon = SymbolRegular.Screenshot24)]
    public class PrintScreenOpensSnipping : BaseCustomizeSetting
    {
        // Windows 11 turned this on by default; Windows 10 keeps the classic clipboard capture.
        protected override IEnumerable<RegistryToggle> RegistryToggles =>
            [
                new()
                {
                    Path = @"HKCU\Control Panel\Keyboard",
                    Name = "PrintScreenKeyForSnippingEnabled",
                    OnValues = [1],
                    OffValues = [0],
                    DefaultValue = Shared.IsWindows11OrGreater ? 1 : 0,
                },
            ];
    }

    #region Boot

    [CustomizeSetting(Section = nameof(Sections.Boot), Icon = SymbolRegular.Info24)]
    public class VerboseStatus : BaseCustomizeSetting
    {
        protected override IEnumerable<RegistryToggle> RegistryToggles =>
            [
                new()
                {
                    Path = @"HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\Policies\System",
                    Name = "VerboseStatus",
                    OnValues = [1],
                    OffValues = [0],
                    DefaultValue = 0,
                },
            ];
    }

    [CustomizeSetting(
        Section = nameof(Sections.Boot),
        Icon = SymbolRegular.Clock24,
        Recommendation = RecommendationState.Depends
    )]
    public class UtcHardwareClock : BaseCustomizeSetting
    {
        protected override IEnumerable<RegistryToggle> RegistryToggles =>
            [
                new()
                {
                    Path = @"HKLM\SYSTEM\CurrentControlSet\Control\TimeZoneInformation",
                    Name = "RealTimeIsUniversal",
                    OnValues = [1],
                    OffValues = [0],
                    DefaultValue = 0,
                },
            ];
    }

    #endregion

    #region Network

    [CustomizeSetting(Section = nameof(Sections.Network), Icon = SymbolRegular.Globe24)]
    public class DisableSmartNameResolution : BaseCustomizeSetting
    {
        protected override IEnumerable<RegistryToggle> RegistryToggles =>
            [
                new()
                {
                    Path = @"HKLM\SOFTWARE\Policies\Microsoft\Windows NT\DNSClient",
                    Name = "DisableSmartNameResolution",
                    OnValues = [1],
                    OffValues = [0],
                    DefaultValue = 0,
                },
            ];
    }

    #endregion

    #region Developer

    [CustomizeSetting(
        Section = nameof(Sections.Developer),
        Icon = SymbolRegular.MoviesAndTv24,
        Condition = typeof(WindowsNEditionCondition)
    )]
    public class MediaFeaturePack : BaseCustomizeSetting
    {
        private const string CapabilityName = "Media.MediaFeaturePack~~~~0.0.1.0";

        // DISM success codes: 0 = done, 3010 = done but a restart is required.
        private const int ErrorSuccessRebootRequired = 3010;

        // The capability is downloaded from Windows Update and can take several minutes.
        private static readonly ProcessRunner LongRunner = new(30 * 60 * 1000);

        public override Task<bool> GetStateAsync() =>
            Task.Run(async () =>
            {
                // InstallPending counts as on: the change is staged until the next restart.
                var script =
                    "$c = Get-WindowsCapability -Online -Name 'Media.MediaFeaturePack*' | "
                    + "Select-Object -First 1; "
                    + "if ($c -and $c.State -like 'Install*') { 'on' } else { 'off' }";
                var result = await LongRunner
                    .RunAsync("powershell.exe", $"-NoProfile -NonInteractive -Command \"{script}\"")
                    .ConfigureAwait(false);
                return result.ExitCode == 0 && result.Stdout.Trim() == "on";
            });

        public override async Task<OpResult> ApplyAsync(object? value, OpCall call)
        {
            if (value is not bool isOn)
                return OpResult.Success();

            var verb = isOn ? "/add-capability" : "/remove-capability";
            var result = await LongRunner
                .RunAsync(
                    "dism.exe",
                    $"/online {verb} /capabilityname:{CapabilityName} /norestart",
                    call.CancellationToken
                )
                .ConfigureAwait(false);

            var description = $"DISM {verb} {CapabilityName} (exit {result.ExitCode})";
            if (result.ExitCode is not (0 or ErrorSuccessRebootRequired))
            {
                var error = string.IsNullOrWhiteSpace(result.Stderr)
                    ? result.Stdout.Trim()
                    : result.Stderr.Trim();
                call.Changes.Add(CapabilityName, description, false, error: error);
                return OpResult.Fail("Failed to change the Media Feature Pack", error);
            }

            // Turning the toggle back is the undo path, so no revert step is stored.
            call.Changes.AddIrreversible(CapabilityName, description);
            return OpResult.Success();
        }
    }

    [CustomizeSetting(
        Section = nameof(Sections.Developer),
        Icon = SymbolRegular.WindowConsole20,
        Condition = typeof(Windows10_2004OrGreaterCondition)
    )]
    public class WindowsSubsystemForLinux : BaseCustomizeSetting
    {
        private const string WslFeature = "Microsoft-Windows-Subsystem-Linux";
        private const string VmPlatformFeature = "VirtualMachinePlatform";

        // DISM success codes: 0 = done, 3010 = done but a restart is required.
        private const int ErrorSuccessRebootRequired = 3010;

        // Feature servicing and the WSL kernel download can take several minutes.
        private static readonly ProcessRunner LongRunner = new(30 * 60 * 1000);

        public override Task<bool> GetStateAsync() =>
            Task.Run(async () =>
            {
                // EnablePending counts as on: the change is staged until the next restart.
                var script =
                    $"$s = @('{WslFeature}','{VmPlatformFeature}') | ForEach-Object "
                    + "{ (Get-WindowsOptionalFeature -Online -FeatureName $_).State }; "
                    + "if (($s | Where-Object { $_ -notlike 'Enable*' }).Count -eq 0) { 'on' } else { 'off' }";
                var result = await LongRunner
                    .RunAsync("powershell.exe", $"-NoProfile -NonInteractive -Command \"{script}\"")
                    .ConfigureAwait(false);
                return result.ExitCode == 0 && result.Stdout.Trim() == "on";
            });

        public override async Task<OpResult> ApplyAsync(object? value, OpCall call)
        {
            if (value is not bool isOn)
                return OpResult.Success();

            var verb = isOn ? "/enable-feature" : "/disable-feature";
            var extra = isOn ? " /all" : string.Empty;
            foreach (var feature in new[] { WslFeature, VmPlatformFeature })
            {
                call.CancellationToken.ThrowIfCancellationRequested();
                var result = await LongRunner
                    .RunAsync(
                        "dism.exe",
                        $"/online {verb} /featurename:{feature}{extra} /norestart",
                        call.CancellationToken
                    )
                    .ConfigureAwait(false);

                var ok = result.ExitCode is 0 or ErrorSuccessRebootRequired;
                var description = $"DISM {verb} {feature} (exit {result.ExitCode})";
                if (!ok)
                {
                    var error = string.IsNullOrWhiteSpace(result.Stderr)
                        ? result.Stdout.Trim()
                        : result.Stderr.Trim();
                    call.Changes.Add(feature, description, false, error: error);
                    return OpResult.Fail($"Failed to change {feature}", error);
                }

                // Turning the toggle back is the undo path, so no revert step is stored.
                call.Changes.AddIrreversible(feature, description);
            }

            if (isOn)
            {
                // Installs or updates the WSL 2 Linux kernel. Best effort: Windows also offers
                // the kernel on the first 'wsl' launch after the restart.
                var update = await LongRunner
                    .RunAsync("wsl.exe", "--update", call.CancellationToken)
                    .ConfigureAwait(false);
                if (update.ExitCode != 0)
                    call.Logger.LogWarning(
                        "wsl --update failed with exit code {Code}; the kernel installs on first launch",
                        update.ExitCode
                    );
                else
                    call.Changes.AddIrreversible("WSL kernel", "wsl --update");
            }

            return OpResult.Success();
        }
    }

    [CustomizeSetting(
        Section = nameof(Sections.Developer),
        Icon = SymbolRegular.DeveloperBoard24,
        Recommendation = RecommendationState.Depends
    )]
    public class DeveloperMode : BaseCustomizeSetting
    {
        protected override CustomizeRefreshScope RefreshScope => CustomizeRefreshScope.Settings;

        protected override IEnumerable<RegistryToggle> RegistryToggles =>
            [
                new()
                {
                    Path = @"HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\AppModelUnlock",
                    Name = "AllowDevelopmentWithoutDevLicense",
                    OnValues = [1],
                    OffValues = [0],
                    DefaultValue = 0,
                },
            ];
    }

    [CustomizeSetting(
        Section = nameof(Sections.Developer),
        Icon = SymbolRegular.Shield24,
        Recommendation = RecommendationState.Depends
    )]
    public class AllowAllTrustedApps : BaseCustomizeSetting
    {
        protected override CustomizeRefreshScope RefreshScope => CustomizeRefreshScope.Settings;

        protected override IEnumerable<RegistryToggle> RegistryToggles =>
            [
                new()
                {
                    Path = @"HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\AppModelUnlock",
                    Name = "AllowAllTrustedApps",
                    OnValues = [1],
                    OffValues = [0],
                    DefaultValue = 0,
                },
            ];
    }

    [CustomizeSetting(
        Section = nameof(Sections.Developer),
        Icon = SymbolRegular.Folder24,
        Recommendation = RecommendationState.On
    )]
    public class LongPathsEnabled : BaseCustomizeSetting
    {
        private const string Path = @"HKLM\SYSTEM\CurrentControlSet\Control\FileSystem";

        protected override CustomizeRefreshScope RefreshScope => CustomizeRefreshScope.Settings;

        protected override IEnumerable<RegistryToggle> RegistryToggles =>
            [
                new()
                {
                    Path = Path,
                    Name = "LongPathsEnabled",
                    OnValues = [1],
                    OffValues = [0],
                    DefaultValue = 0,
                },
            ];
    }

    #endregion

    [CustomizeSetting(
        Section = nameof(Sections.Power),
        Icon = SymbolRegular.BatteryCharge24,
        Condition = typeof(Windows11Condition)
    )]
    public class ShowBatteryPercentage : BaseCustomizeSetting
    {
        private const string RegPath =
            @"HKCU\Software\Microsoft\Windows\CurrentVersion\Explorer\Advanced";
        private const string RegName = "IsBatteryPercentageEnabled";

        protected override CustomizeRefreshScope RefreshScope => CustomizeRefreshScope.Settings;

        protected override IEnumerable<RegistryToggle> RegistryToggles =>
            [
                new()
                {
                    Path = RegPath,
                    Name = RegName,
                    OnValues = [1],
                    OffValues = [0],
                    DefaultValue = 0,
                },
            ];
    }
}
