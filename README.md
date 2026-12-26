# POS multi-brand

تمام هدرها و سورس‌ها در repo نگهداری می‌شوند. هر سه پوشهٔ برند باید کنار repo بمانند.
برای ساخت نسخهٔ مانیتور در ویژوال استودیو فایل زیر را باز کنید و Debug یا Release را انتخاب کنید.

    brand_monitor/IDE_VS/PosApp.sln

در Developer Command Prompt از ریشهٔ پروژه هم می‌توانید این فرمان‌ها را اجرا کنید.

    brand_monitor\monitor_platform\build.cmd Debug
    brand_monitor\monitor_platform\build.cmd Release

خروجی هر پیکربندی داخل پوشهٔ همان برند در monitor_platform قرار می‌گیرد.
برای تست‌های میزبان از داخل repo اجرا کنید.

    python3 tests/architecture/check_layers.py
    python3 tests/architecture/check_c89.py
    sh tests/architecture/check.sh
    sh tests/run_venon.sh

ورک‌اسپیس‌های نیولند و پرولین در این مرحله با GNU Make و GCC روی لینوکس کتابخانهٔ مشترک را می‌سازند.
هر دو از repo/build/shared.mk استفاده می‌کنند. برای ساخت فایل قابل نصب باید PAL، راه‌اندازی، لینک و بسته‌بندی هر دستگاه اضافه شود.

    make -C brand_newland/build CONFIG=Debug
    make -C brand_prolin/prolin_newapp CONFIG=Release

فایل libshared.a در out هر ورک‌اسپیس قرار می‌گیرد. موقع استفاده از کامپایلر دیگر ابتدا make clean همان ورک‌اسپیس را اجرا کنید.
