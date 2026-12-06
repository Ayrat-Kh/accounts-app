# Native code (BoundViewModel.hpp) calls StateListener.onChange by name, so
# R8 must not rename or remove it.
-keep interface com.airatkhisamiev.accounts.core.StateListener { *; }
-keep class * implements com.airatkhisamiev.accounts.core.StateListener { *; }
-keepclasseswithmembernames class * { native <methods>; }
