using OptimizingDuck.UI.ViewModels.Pages;
using Wpf.Ui.Abstractions.Controls;

namespace OptimizingDuck.UI.Pages;

public partial class LegacyRevertsPage : INavigableView<LegacyRevertsViewModel>
{
    public LegacyRevertsPage(LegacyRevertsViewModel viewModel)
    {
        ViewModel = viewModel;
        DataContext = this;

        InitializeComponent();
    }

    public LegacyRevertsViewModel ViewModel { get; }
}
