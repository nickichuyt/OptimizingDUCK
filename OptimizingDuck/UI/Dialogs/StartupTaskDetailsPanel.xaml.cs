using System.Windows.Controls;
using StartupTask = OptimizingDuck.Domain.Optimizations.Models.StartupManager.StartupTask;

namespace OptimizingDuck.UI.Dialogs;

public partial class StartupTaskDetailsPanel : UserControl
{
    public StartupTaskDetailsPanel(StartupTask task)
    {
        InitializeComponent();
        DataContext = task;
    }
}
