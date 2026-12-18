#pragma once
#include "WRLInProcessWinRTComponent.CustomExceptionWRL.g.h"

#include "../Server/Microsoft.SDKSamples.Kitchen.h"

namespace winrt::SDKTemplate::WRLInProcessWinRTComponent::implementation
{
    struct CustomExceptionWRL : CustomExceptionWRLT<CustomExceptionWRL>
    {
        CustomExceptionWRL();

        void Start_Click(
                winrt::Windows::Foundation::IInspectable const& sender,
                winrt::Windows::UI::Xaml::RoutedEventArgs const& e);
    };
}
namespace winrt::SDKTemplate::WRLInProcessWinRTComponent::factory_implementation
{
    struct CustomExceptionWRL : CustomExceptionWRLT<CustomExceptionWRL, implementation::CustomExceptionWRL>
    {
    };
}
