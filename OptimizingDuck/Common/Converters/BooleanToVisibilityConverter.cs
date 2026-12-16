using System.Windows;

namespace OptimizingDuck.Common.Converters;

public sealed class BooleanToVisibilityConverter()
    : BooleanConverter<Visibility>(Visibility.Visible, Visibility.Collapsed);
