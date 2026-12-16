#if DEBUG
using OptimizingDuck.UI.Pages.Optimizations;
using OptimizingDuck.UI.ViewModels.Optimizer;

namespace OptimizingDuck.UI.Pages;

/// <summary>
///     Provides the page that shows the debug category.
/// </summary>
public sealed class DebugOptimizerPage(OptimizationCategoryViewModel viewModel)
    : OptimizationPage(viewModel);
#endif
