using OptimizingDuck.UI.ViewModels.Pages;
using Wpf.Ui.Abstractions.Controls;

namespace OptimizingDuck.UI.Pages;

public partial class DiskCleanupPage : INavigableView<DiskCleanupViewModel>
{
    public DiskCleanupPage(DiskCleanupViewModel viewModel)
    {
        ViewModel = viewModel;
        DataContext = this;

        InitializeComponent();
    }

    public DiskCleanupViewModel ViewModel { get; }
}
