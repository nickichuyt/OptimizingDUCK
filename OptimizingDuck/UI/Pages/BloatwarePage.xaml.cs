using OptimizingDuck.UI.ViewModels.Pages;
using Wpf.Ui.Abstractions.Controls;

namespace OptimizingDuck.UI.Pages;

public partial class BloatwarePage : INavigableView<BloatwareViewModel>
{
    public BloatwarePage(BloatwareViewModel viewModel)
    {
        ViewModel = viewModel;
        DataContext = this;

        InitializeComponent();
    }

    public BloatwareViewModel ViewModel { get; }
}
