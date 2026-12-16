using OptimizingDuck.UI.ViewModels.Pages;
using Wpf.Ui.Abstractions.Controls;

namespace OptimizingDuck.UI.Pages;

public partial class DashboardPage : INavigableView<DashboardViewModel>
{
    public DashboardPage(DashboardViewModel viewModel)
    {
        ViewModel = viewModel;
        DataContext = this;

        InitializeComponent();
    }

    public DashboardViewModel ViewModel { get; }
}
