using OptimizingDuck.UI.ViewModels.Pages;
using Wpf.Ui.Abstractions.Controls;

namespace OptimizingDuck.UI.Pages;

public partial class SettingsPage : INavigableView<SettingsViewModel>
{
    public SettingsPage(SettingsViewModel viewModel)
    {
        ViewModel = viewModel;
        DataContext = this;
        InitializeComponent();
    }

    public SettingsViewModel ViewModel { get; }
}
