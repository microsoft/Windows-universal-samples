#pragma once
#include "WRLInProcessWinRTComponent.CustomException.g.h"

namespace winrt::SDKTemplate::WRLInProcessWinRTComponent::implementation
{
    struct CustomException : CustomExceptionT<CustomException>
    {
        CustomException();

        void Start_Click(
                winrt::Windows::Foundation::IInspectable const& sender,
                winrt::Windows::UI::Xaml::RoutedEventArgs const& e);
    };
}
namespace winrt::SDKTemplate::WRLInProcessWinRTComponent::factory_implementation
{
    struct CustomException : CustomExceptionT<CustomException, implementation::CustomException>
    {
    };
}
