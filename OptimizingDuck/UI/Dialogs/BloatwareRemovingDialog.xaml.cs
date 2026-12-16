using System.Windows.Controls;

namespace OptimizingDuck.UI.Dialogs;

public partial class BloatwareRemovingDialog : UserControl
{
    private readonly ProcessingTaskbarProgressTracker _taskbarTracker;

    public BloatwareRemovingDialog()
    {
        InitializeComponent();
        _taskbarTracker = new ProcessingTaskbarProgressTracker(this);
    }
}
