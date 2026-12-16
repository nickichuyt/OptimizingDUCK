using Microsoft.Extensions.Configuration;
using Microsoft.Extensions.DependencyInjection;
using OptimizingDuck.Common.Extensions;
using OptimizingDuck.Common.Helpers;
using OptimizingDuck.Domain.Abstractions;
using OptimizingDuck.Domain.Configuration;
using OptimizingDuck.Services.Configuration;
using OptimizingDuck.Services.Customize;
using OptimizingDuck.Services.Optimization;
using OptimizingDuck.Services.Revert;
using OptimizingDuck.Services.System;
using OptimizingDuck.Services.System.Primitives;
using OptimizingDuck.Services.UI;
using OptimizingDuck.UI.Pages;
using OptimizingDuck.UI.ViewModels;
using OptimizingDuck.UI.ViewModels.Dialogs;
using OptimizingDuck.UI.ViewModels.Pages;
using OptimizingDuck.UI.ViewModels.Windows;
using OptimizingDuck.UI.Windows;
using Wpf.Ui;
using Wpf.Ui.DependencyInjection;

namespace OptimizingDuck;

/// <summary>
///     Application DI registrations, separated from the hosting bootstrap in
///     <see cref="App"/> so the whole graph can be built in a test.
/// </summary>
public static class ApplicationServiceCollectionExtensions
{
    /// <summary>
    ///     Registers the WPF shell, pages, view models, and application services.
    /// </summary>
    /// <remarks>
    ///     Every service here is a singleton: the app has a single window and a single
    ///     settings file. Per-operation state (the <c>ChangeSet</c>) is created by
    ///     <c>OptimizationService</c> for each apply, not by DI.
    /// </remarks>
    public static IServiceCollection AddOptimizerApplication(
        this IServiceCollection services,
        IConfiguration configuration
    )
    {
        ArgumentNullException.ThrowIfNull(services);
        ArgumentNullException.ThrowIfNull(configuration);

        services.Configure<AppSettings>(configuration);

        // Registered explicitly so the graph is buildable without the host builder, which
        // otherwise supplies IConfiguration implicitly.
        services.AddSingleton<IConfiguration>(configuration);

        services.AddNavigationViewPageProvider();
        services.AddSingleton<INavigationService, NavigationService>();
        services.AddSingleton<IContentDialogService, ContentDialogService>();
        services.AddSingleton<ISnackbarService, SnackbarService>();

        services.AddSingleton<MainWindow>();
        services.AddSingleton<MainWindowViewModel>();

        services.AddSingleton<DashboardViewModel>();
        services.AddSingleton<DashboardPage>();
        services.AddSingleton<OptimizeViewModel>();
        services.AddSingleton<OptimizePage>();
        services.AddSingleton<LegacyRevertsViewModel>();
        services.AddSingleton<LegacyRevertsPage>();
        services.AddSingleton<SettingsViewModel>();
        services.AddSingleton<SettingsPage>();
        services.AddSingleton<BloatwareViewModel>();
        services.AddSingleton<BloatwarePage>();
        services.AddSingleton<DiskCleanupViewModel>();
        services.AddSingleton<DiskCleanupPage>();
        services.AddSingleton<StartupManagerViewModel>();
        services.AddSingleton<StartupManagerPage>();
        services.AddSingleton<ScheduledTasksViewModel>();
        services.AddSingleton<ScheduledTasksPage>();

        services.AddTransient<LegalDialogViewModel>();
        services.AddTransient<OptimizingDuck.UI.Dialogs.LegalDialog>();

        services.AddSingleton<CustomizeViewModel>();
        services.AddSingleton<CustomizePage>();
        services.AddAllCustomizeCategoryPages();

        services.AddAllOptimizationPages();

        services.AddSingleton<ConfigManager>();
        services.AddSingleton(TimeProvider.System);

        services.AddSingleton<ProcessRunner>();
        services.AddSingleton<PowerPlanService>();
        services.AddSingleton<SystemRestoreService>();
        services.AddSingleton<ShellService>();
        services.AddSingleton<RevertManager>();
        services.AddSingleton<OptimizationRegistry>();
        services.AddSingleton<CustomizeRegistry>();
        services.AddSingleton<OperationRunner>();
        services.AddSingleton<ToolRunPresenter>();
        services.AddSingleton<OptimizationService>();
        services.AddSingleton<BloatwareService>();
        services.AddSingleton<DiskCleanupService>();
        services.AddSingleton<StartupManagerService>();
        services.AddSingleton<SystemInfoService>();
        services.AddSingleton<StreamService>();
        services.AddSingleton<UpdaterService>();
        services.AddSingleton<IRegistryWatcher, RegistryWatcher>();
        services.AddSingleton<UserErrorSurface>();

        return services;
    }
}
