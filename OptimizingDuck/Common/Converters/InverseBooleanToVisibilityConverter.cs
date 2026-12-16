using System.Windows;

namespace OptimizingDuck.Common.Converters;

public sealed class InverseBooleanToVisibilityConverter()
    : BooleanConverter<Visibility>(Visibility.Collapsed, Visibility.Visible);
