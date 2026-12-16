using OptimizingDuck.UI.ViewModels.Optimizer;
using Wpf.Ui.Abstractions.Controls;

namespace OptimizingDuck.UI.Pages.Optimizations;

public partial class OptimizationPage : INavigableView<OptimizationCategoryViewModel>
{
    public OptimizationPage(OptimizationCategoryViewModel viewModel)
    {
        ViewModel = viewModel;
        DataContext = this;

        InitializeComponent();
    }

    public OptimizationCategoryViewModel ViewModel { get; }
}
