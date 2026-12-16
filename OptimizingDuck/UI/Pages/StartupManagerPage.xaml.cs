using OptimizingDuck.UI.ViewModels.Pages;
using Wpf.Ui.Abstractions.Controls;

namespace OptimizingDuck.UI.Pages;

public partial class StartupManagerPage : INavigableView<StartupManagerViewModel>
{
    public StartupManagerPage(StartupManagerViewModel viewModel)
    {
        ViewModel = viewModel;
        DataContext = this;
        InitializeComponent();
    }

    public StartupManagerViewModel ViewModel { get; }
}
