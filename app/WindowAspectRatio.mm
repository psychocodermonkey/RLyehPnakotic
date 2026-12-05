// SPDX-FileCopyrightText: 2026 A.D. (PsychoCoderMonkey) <andrew.dixon@rlyeh.dev>
// SPDX-License-Identifier: GPL-3.0-only

#include <QGuiApplication>
#include <QWindow>

#import <AppKit/AppKit.h>

void constrainWindowAspectRatio(QWindow* window)
{
  if (!window || QGuiApplication::platformName() != QStringLiteral("cocoa"))
    return;

  auto* view = reinterpret_cast<NSView*>(window->winId());

  if (NSWindow* nativeWindow = view.window)
    nativeWindow.contentAspectRatio = NSMakeSize(16, 10);
}
