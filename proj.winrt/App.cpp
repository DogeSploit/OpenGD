/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
****************************************************************************/

#include "App.h"
#include "OpenGLESPage.h"

using namespace winrt;
using namespace Windows::ApplicationModel;
using namespace Windows::ApplicationModel::Activation;
using namespace Windows::Foundation;
using namespace Windows::UI::Xaml;
using namespace Windows::UI::Xaml::Controls;
using namespace Windows::UI::Xaml::Navigation;
using namespace AxmolAppWinRT;
using namespace AxmolAppWinRT::implementation;

App::App()
{
    Suspending({ this, &App::OnSuspending });
    Resuming({ this, &App::OnResuming });
}

void App::OnLaunched(LaunchActivatedEventArgs const& e)
{
    Frame rootFrame{ nullptr };
    auto content = Window::Current().Content();
    if (content)
        rootFrame = content.try_as<Frame>();

    if (rootFrame == nullptr)
    {
        rootFrame = Frame();
        rootFrame.NavigationFailed({ this, &App::OnNavigationFailed });
    }

    if (e.PrelaunchActivated() == false)
    {
        if (rootFrame.Content() == nullptr)
            rootFrame.Content(winrt::make<OpenGLESPage>(&mOpenGLES));

        Window::Current().Content(rootFrame);
        Window::Current().Activate();
    }
}

void App::OnSuspending(IInspectable const&, SuspendingEventArgs const&)
{
}

void App::OnResuming(IInspectable const&, IInspectable const&)
{
    if (mPage)
        mPage.as<OpenGLESPage>()->SetVisibility(true);
}

void App::OnNavigationFailed(IInspectable const&, NavigationFailedEventArgs const&)
{
}
