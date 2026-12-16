using System.IO;
using Microsoft.Extensions.Logging;
using OptimizingDuck.Common.Extensions;
using OptimizingDuck.Domain.Abstractions;
using OptimizingDuck.Domain.Attributes;
using OptimizingDuck.Domain.Execution;
using OptimizingDuck.Domain.Optimizations.Models;
using OptimizingDuck.Domain.Optimizations.Models.Services;
using OptimizingDuck.Domain.UI;
using OptimizingDuck.Services.Configuration;
using OptimizingDuck.Services.System;
using OptimizingDuck.Services.System.Primitives;
using OptimizingDuck.UI.Pages.Optimize.Categories;
using Wpf.Ui.Controls;

namespace OptimizingDuck.Domain.Optimizations.Categories;

[OptimizationCategory(typeof(BloatwareAndServicesOptimizerPage))]
public class BloatwareAndServices()
    : OptimizationCategoryBase(OptimizationCategoryOrder.BloatwareAndServices)
{
    [Optimization(
        Id = "E3C970B0-129D-4354-BAE4-2732E5BACCF7",
        Risk = OptimizationRisk.Safe,
        Tags = OptimizationTags.System | OptimizationTags.Disk
    )]
    public class DisablePreinstalledApps : DeclarativeOptimization
    {
        private const string ContentDeliveryPath =
            @"HKCU\SOFTWARE\Microsoft\Windows\CurrentVersion\ContentDeliveryManager";

        protected override RegistryItem[] RegistryItems { get; } =
        [
            new(ContentDeliveryPath, "PreInstalledAppsEnabled", 0),
            new(ContentDeliveryPath, "PreInstalledAppsEverEnabled", 0),
            new(ContentDeliveryPath, "OemPreInstalledAppsEnabled", 0),
            new(ContentDeliveryPath, "SilentInstalledAppsEnabled", 0),
        ];

        public override OptimizationMetadata Metadata { get; } =
            new()
            {
                Impacts =
                [
                    Improves(ImpactArea.Clutter),
                    Improves(ImpactArea.Storage),
                    Improves(ImpactArea.Privacy),
                ],
                Sources =
                [
                    Source(
                        "AllowWindowsConsumerFeatures Policy CSP - Microsoft Learn",
                        "https://learn.microsoft.com/en-us/windows/client-management/mdm/policy-csp-experience#allowwindowsconsumerfeatures"
                    ),
                ],
            };
    }

    [Optimization(
        Id = "1D6DCDDC-B7E0-4999-8360-A8EAAD6E136C",
        Risk = OptimizationRisk.Safe,
        Tags = OptimizationTags.System | OptimizationTags.Performance | OptimizationTags.Ram
    )]
    public class DisableUnusedLegacyServices : DeclarativeOptimization
    {
        // Strictly DowngradeOnly and disjoint from Telemetry, Error Reporting, Location,
        // Search Indexing, and optional hardware features.
        protected override ServiceItem[] Services { get; } =
        [
            ServiceItem.Disable("Fax"),
            ServiceItem.Disable("RemoteRegistry"),
            ServiceItem.Disable("RetailDemo"),
            ServiceItem.Disable("AJRouter"),
            ServiceItem.Disable("shpamsvc"),
            ServiceItem.Disable("AppVClient"),
            ServiceItem.Disable("AssignedAccessManagerSvc"),
            ServiceItem.Disable("DialogBlockingService"),
            ServiceItem.Disable("UevAgentService"),
            ServiceItem.Disable("NetTcpPortSharing"),
            ServiceItem.Disable("RemoteAccess"),
            ServiceItem.Manual("CscService"),
        ];

        public override OptimizationMetadata Metadata { get; } =
            new()
            {
                Impacts =
                [
                    Improves(ImpactArea.Performance),
                    Improves(ImpactArea.Memory),
                    Improves(ImpactArea.Security),
                ],
                Sources =
                [
                    Source(
                        "Guidance on disabling Windows system services - Microsoft Learn",
                        "https://learn.microsoft.com/en-us/windows/iot/iot-enterprise/optimize/services#system-services"
                    ),
                    Source(
                        "Security guidelines for disabling system services - Microsoft Learn",
                        "https://learn.microsoft.com/en-us/windows-server/security/windows-services/security-guidelines-for-disabling-system-services-in-windows-server#remote-registry"
                    ),
                ],
                RequiresRestart = RestartRequirement.Reboot,
            };
    }

    [Optimization(
        Id = "F85534F4-EDDF-471E-B8A4-7A174584B178",
        Risk = OptimizationRisk.Moderate,
        Tags = OptimizationTags.System | OptimizationTags.Performance | OptimizationTags.Ram
    )]
    public class DisableOptionalFeatureServices : BaseOptimization, IConfigurableOptimization
    {
        private sealed record FeatureServiceGroup(
            string Key,
            SymbolRegular Icon,
            ServiceItem[] Services
        );

        private static readonly FeatureServiceGroup[] Groups =
        [
            new(
                "DisablePrinting",
                SymbolRegular.Print24,
                [ServiceItem.Disable("Spooler"), ServiceItem.Disable("PrintNotify")]
            ),
            new(
                "DisableBluetooth",
                SymbolRegular.Bluetooth24,
                [
                    ServiceItem.Disable("bthserv"),
                    ServiceItem.Disable("BthAvctpSvc"),
                    ServiceItem.Disable("BTAGService"),
                    ServiceItem.Disable("BthHFSrv"),
                ]
            ),
            new(
                "DisableXbox",
                SymbolRegular.Games24,
                [
                    ServiceItem.Disable("XblAuthManager"),
                    ServiceItem.Disable("XblGameSave"),
                    ServiceItem.Disable("XboxGipSvc"),
                    ServiceItem.Disable("XboxNetApiSvc"),
                ]
            ),
            new(
                "DisableLanSharing",
                SymbolRegular.Share24,
                [
                    ServiceItem.Disable("LanmanServer"),
                    ServiceItem.Disable("FDResPub"),
                    ServiceItem.Disable("fdPHost"),
                    ServiceItem.Disable("SSDPSRV"),
                    ServiceItem.Disable("upnphost"),
                    ServiceItem.Disable("WMPNetworkSvc"),
                ]
            ),
            new(
                "DisableBiometrics",
                SymbolRegular.Fingerprint24,
                [ServiceItem.Disable("WbioSrvc")]
            ),
            new(
                "DisableRemoteDesktop",
                SymbolRegular.Desktop24,
                [
                    ServiceItem.Disable("TermService"),
                    ServiceItem.Disable("UmRdpService"),
                    ServiceItem.Disable("SessionEnv"),
                ]
            ),
        ];

        public bool RequiresAtLeastOneSelection => true;

        public override OptimizationMetadata Metadata { get; } =
            new()
            {
                Impacts =
                [
                    Improves(ImpactArea.Memory),
                    Improves(ImpactArea.Performance),
                    Costs(ImpactArea.Features),
                ],
                Sources =
                [
                    Source(
                        "Guidance on disabling Windows system services - Microsoft Learn",
                        "https://learn.microsoft.com/en-us/windows/iot/iot-enterprise/optimize/services#system-services"
                    ),
                    Source(
                        "Security guidelines for disabling system services - Microsoft Learn",
                        "https://learn.microsoft.com/en-us/windows-server/security/windows-services/security-guidelines-for-disabling-system-services-in-windows-server"
                    ),
                    Source(
                        "KB5005010: Restricting printer driver installation (Print Spooler) - Microsoft Support",
                        "https://support.microsoft.com/en-us/servicing/os/windows/2021/07/kb5005010-restricting-installation-of-new-printer-drivers-after-applying-the-july-6-2021-updates"
                    ),
                ],
                RequiresRestart = RestartRequirement.Reboot,
            };

        public IReadOnlyList<OptimizationOption> GetOptions(
            SystemInfo snapshot,
            IReadOnlyDictionary<string, string>? previousSelections = null
        ) =>
            [
                .. Groups.Select(group =>
                    ToggleOption(
                        group.Key,
                        previousSelections.GetBool(group.Key, false),
                        StateProbe.ServicesAtLeast(group.Services) == true,
                        group.Icon
                    )
                ),
            ];

        public override Task<bool?> IsSystemAtTargetAsync(
            SystemInfo snapshot,
            IReadOnlyDictionary<string, string>? appliedOptions = null,
            CancellationToken cancellationToken = default
        )
        {
            if (appliedOptions is null)
                return Task.FromResult<bool?>(null);

            var selectedServices = Groups
                .Where(g => appliedOptions.GetBool(g.Key))
                .SelectMany(g => g.Services)
                .ToArray();

            return Task.FromResult(
                selectedServices.Length == 0 ? null : StateProbe.ServicesAtLeast(selectedServices)
            );
        }

        public override async Task<ApplyResult> ApplyAsync(
            IProgress<ProcessingProgress> progress,
            OptimizationContext context
        )
        {
            var selectedServices = Groups
                .Where(g => context.Options.GetBool(g.Key))
                .SelectMany(g => g.Services)
                .ToList();

            if (selectedServices.Count == 0)
            {
                context.Changes.AddSkip(
                    ServiceStrings.ServiceName,
                    Loc.Instance[$"{Prefix}.NoSelection"]
                );
                return context.Changes.ToApplyResult();
            }

            await ServiceProcessService.ChangeServiceStartupTypeAsync(
                context,
                selectedServices,
                progress
            );
            context.Logger.LogInformation(
                "Configured {Count} optional feature services",
                selectedServices.Count
            );
            return context.Changes.ToApplyResult();
        }
    }

    [Optimization(
        Id = "A08AC843-C98F-497F-8ADD-47E8C14C20B2",
        Risk = OptimizationRisk.Moderate,
        Tags = OptimizationTags.Disk | OptimizationTags.Performance | OptimizationTags.Ram
    )]
    public class DisableSearchIndexing : DeclarativeOptimization
    {
        protected override ServiceItem[] Services { get; } = [ServiceItem.Disable("WSearch")];

        public override OptimizationMetadata Metadata { get; } =
            new()
            {
                Impacts =
                [
                    Improves(ImpactArea.Storage),
                    Improves(ImpactArea.Performance),
                    Costs(ImpactArea.Features),
                ],
                Sources =
                [
                    Source(
                        "Search indexing in Windows - Microsoft Support",
                        "https://support.microsoft.com/en-us/windows/experience/performance-optimization/search-indexing-in-windows"
                    ),
                    Source(
                        "Windows Search (WSearch) service - Microsoft Learn",
                        "https://learn.microsoft.com/en-us/windows/iot/iot-enterprise/optimize/services#system-services"
                    ),
                ],
            };
    }

    [Optimization(
        Id = "B6280756-2414-47F3-9B7A-DE3E2EE9A28D",
        Risk = OptimizationRisk.Safe,
        Tags = OptimizationTags.Ram | OptimizationTags.Power | OptimizationTags.System
    )]
    public class DisableEdgeBackground : DeclarativeOptimization
    {
        private const string EdgePolicyPath = @"HKLM\SOFTWARE\Policies\Microsoft\Edge";

        protected override RegistryItem[] RegistryItems { get; } =
        [
            new(EdgePolicyPath, "StartupBoostEnabled", 0),
            new(EdgePolicyPath, "BackgroundModeEnabled", 0),
        ];

        protected override ServiceItem[] Services { get; } =
        [ServiceItem.Manual("edgeupdate"), ServiceItem.Manual("edgeupdatem")];

        public override OptimizationMetadata Metadata { get; } =
            new()
            {
                Impacts = [Improves(ImpactArea.Memory), Improves(ImpactArea.Power)],
                Sources =
                [
                    Source(
                        "StartupBoostEnabled Policy - Microsoft Learn",
                        "https://learn.microsoft.com/en-us/deployedge/microsoft-edge-policies/startupboostenabled"
                    ),
                    Source(
                        "BackgroundModeEnabled Policy - Microsoft Learn",
                        "https://learn.microsoft.com/en-us/deployedge/microsoft-edge-policies/backgroundmodeenabled"
                    ),
                ],
            };
    }

    [Optimization(
        Id = "F9DE60CF-1042-4CD8-8E0A-6D8C66D1CC8F",
        Risk = OptimizationRisk.Risky,
        Tags = OptimizationTags.System | OptimizationTags.Disk | OptimizationTags.Privacy
    )]
    public class RemoveMicrosoftEdge : BaseOptimization
    {
        // Microsoft Edge Stable app ID used by Microsoft Edge Update policies.
        private const string EdgeStableAppId = "{56EB18F8-B008-4CBD-B6D2-8C97FE7E9062}";

        // Chromium installer status: UNINSTALL_SUCCESSFUL.
        private const int UninstallSuccessful = 19;

        private static readonly ProcessRunner Runner = new(10 * 60 * 1000);

        internal static readonly RegistryItem[] ReinstallBlockers =
        [
            new(@"HKLM\SOFTWARE\Microsoft\EdgeUpdate", "DoNotUpdateToEdgeWithChromium", 1),
            new(@"HKLM\SOFTWARE\Policies\Microsoft\EdgeUpdate", $"Install{EdgeStableAppId}", 0),
        ];

        public override OptimizationMetadata Metadata { get; } =
            new()
            {
                Impacts =
                [
                    Improves(ImpactArea.Storage),
                    Improves(ImpactArea.Clutter),
                    Improves(ImpactArea.Privacy),
                    Costs(ImpactArea.Features),
                    Costs(ImpactArea.Stability),
                ],
                Sources =
                [
                    Source(
                        "Blocker toolkit to disable automatic delivery of Microsoft Edge - Microsoft Learn",
                        "https://learn.microsoft.com/en-us/deployedge/microsoft-edge-blocker-toolkit"
                    ),
                    Source(
                        "Microsoft Edge Update policies (Install) - Microsoft Learn",
                        "https://learn.microsoft.com/en-us/deployedge/microsoft-edge-update-policies#install"
                    ),
                ],
                RequiresRestart = RestartRequirement.SignOut,
            };

        private static string EdgeApplicationDirectory =>
            Path.Combine(
                Environment.GetFolderPath(Environment.SpecialFolder.ProgramFilesX86),
                "Microsoft",
                "Edge",
                "Application"
            );

        internal static bool IsEdgeInstalled() =>
            File.Exists(Path.Combine(EdgeApplicationDirectory, "msedge.exe"));

        public override Task<bool?> IsSystemAtTargetAsync(
            SystemInfo snapshot,
            IReadOnlyDictionary<string, string>? appliedOptions = null,
            CancellationToken cancellationToken = default
        )
        {
            cancellationToken.ThrowIfCancellationRequested();
            return Task.FromResult(
                StateProbe.All(!IsEdgeInstalled(), StateProbe.RegistryMatches(ReinstallBlockers))
            );
        }

        public override async Task<ApplyResult> ApplyAsync(
            IProgress<ProcessingProgress> progress,
            OptimizationContext context
        )
        {
            var ct = context.CancellationToken;

            // Step 1: block Edge Update from reinstalling the browser. Undoable.
            Report(progress, "BlockReinstall");
            RegistryService.Write(context, ReinstallBlockers);

            // Step 2: close every Edge window so the installer can remove its files.
            Report(progress, "Closing");
            await Runner.RunAsync("taskkill.exe", "/f /t /im msedge.exe", ct).ConfigureAwait(false);

            // Step 3: run Edge's own uninstaller. WebView2 Runtime is a separate product and
            // stays installed because Widgets, Teams, Outlook and many apps depend on it.
            Report(progress, "Uninstalling");
            if (IsEdgeInstalled())
            {
                var uninstalled = await RunUninstallersAsync(context, ct).ConfigureAwait(false);
                if (!uninstalled && IsEdgeInstalled())
                    uninstalled = await RunWithLegacyStubAsync(context, ct).ConfigureAwait(false);

                if (IsEdgeInstalled())
                {
                    context.Changes.Add(
                        "Microsoft Edge",
                        "Uninstall Microsoft Edge",
                        false,
                        error: "Microsoft Edge is still installed after running its uninstaller."
                    );
                }
                else
                {
                    context.Changes.AddIrreversible("Microsoft Edge", "Uninstall Microsoft Edge");
                }
            }
            else
            {
                context.Changes.AddSkip("Microsoft Edge", "Microsoft Edge is not installed");
            }

            // Step 4: remove leftover Edge shortcuts from the desktop and Start menu.
            Report(progress, "Shortcuts");
            RemoveShortcuts(context);

            return context.Changes.ToApplyResult();
        }

        private void Report(IProgress<ProcessingProgress>? progress, string step) =>
            progress?.Report(
                new ProcessingProgress
                {
                    Message = Loc.Instance[$"{ProgressPrefix}.{step}"],
                    IsIndeterminate = true,
                }
            );

        private static async Task<bool> RunUninstallersAsync(
            OptimizationContext context,
            CancellationToken ct
        )
        {
            if (!Directory.Exists(EdgeApplicationDirectory))
                return false;

            var success = false;
            foreach (
                var setup in Directory.EnumerateFiles(
                    EdgeApplicationDirectory,
                    "setup.exe",
                    SearchOption.AllDirectories
                )
            )
            {
                ct.ThrowIfCancellationRequested();
                var result = await Runner
                    .RunAsync(
                        setup,
                        "--uninstall --system-level --verbose-logging --force-uninstall",
                        ct
                    )
                    .ConfigureAwait(false);
                context.Logger.LogInformation(
                    "Edge uninstaller {Path} exited with {Code}",
                    setup,
                    result.ExitCode
                );
                success |= result.ExitCode is 0 or UninstallSuccessful;
            }

            return success;
        }

        /// <summary>
        ///     Outside the EEA the Edge installer refuses to uninstall unless the legacy
        ///     EdgeHTML stub is present. A temporary empty stub file lets it proceed; the stub
        ///     is removed again afterwards.
        /// </summary>
        private static async Task<bool> RunWithLegacyStubAsync(
            OptimizationContext context,
            CancellationToken ct
        )
        {
            var stubDirectory = Path.Combine(
                Environment.GetFolderPath(Environment.SpecialFolder.Windows),
                "SystemApps",
                "Microsoft.MicrosoftEdge_8wekyb3d8bbwe"
            );
            var stub = Path.Combine(stubDirectory, "MicrosoftEdge.exe");
            var createdDirectory = false;
            var createdStub = false;
            try
            {
                if (!Directory.Exists(stubDirectory))
                {
                    Directory.CreateDirectory(stubDirectory);
                    createdDirectory = true;
                }

                if (!File.Exists(stub))
                {
                    await File.WriteAllBytesAsync(stub, [], ct).ConfigureAwait(false);
                    createdStub = true;
                }

                return await RunUninstallersAsync(context, ct).ConfigureAwait(false);
            }
            catch (Exception ex) when (ex is IOException or UnauthorizedAccessException)
            {
                context.Logger.LogWarning(ex, "Could not prepare the Edge uninstall stub");
                return false;
            }
            finally
            {
                try
                {
                    if (createdStub)
                        File.Delete(stub);
                    if (
                        createdDirectory
                        && !Directory.EnumerateFileSystemEntries(stubDirectory).Any()
                    )
                        Directory.Delete(stubDirectory);
                }
                catch (Exception ex) when (ex is IOException or UnauthorizedAccessException)
                {
                    context.Logger.LogWarning(ex, "Could not remove the Edge uninstall stub");
                }
            }
        }

        private static void RemoveShortcuts(OptimizationContext context)
        {
            string[] folders =
            [
                Environment.GetFolderPath(Environment.SpecialFolder.CommonDesktopDirectory),
                Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory),
                Environment.GetFolderPath(Environment.SpecialFolder.CommonPrograms),
                Environment.GetFolderPath(Environment.SpecialFolder.Programs),
                Path.Combine(
                    Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData),
                    @"Microsoft\Internet Explorer\Quick Launch\User Pinned\TaskBar"
                ),
            ];

            foreach (var folder in folders.Where(f => !string.IsNullOrEmpty(f)))
            {
                var shortcut = Path.Combine(folder, "Microsoft Edge.lnk");
                if (!File.Exists(shortcut))
                    continue;
                try
                {
                    File.Delete(shortcut);
                    context.Changes.AddIrreversible("Microsoft Edge shortcut", shortcut);
                }
                catch (Exception ex) when (ex is IOException or UnauthorizedAccessException)
                {
                    context.Changes.Add(
                        "Microsoft Edge shortcut",
                        shortcut,
                        false,
                        error: ex.Message
                    );
                }
            }
        }
    }
}
