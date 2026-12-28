# POS multi-brand

## موتور ISO 8583

در Debug و Release تمام مسیرهای فعال ECD از موتور واحد `hps/iso8583_engine` استفاده می‌کنند. انتخاب آزمایشی موتور از منوی پشتیبانی حذف شده است. شناسهٔ غیرفعال `isoBillPaymentInq` همچنان نگاشت عملیاتی ECD ندارد. پرداخت قبض و تأیید و برگشت آن در مسیر فعال هستند.

[راهنمای موتور و تعریف پروفایل](repo/inc/hps/iso8583_engine/README.fa.md) شامل نمونهٔ C89، ساختار فایل‌ها، مدیریت حافظه و رابط MAC است. قرارداد تبدیل رکورد تراکنش در `app/iso8583` مستقل از موتور HPS است.

## ساخت و آزمون

پروژه را در پوشهٔ خالی استخراج و از نو بسازید تا فایل‌های حذف‌شده و آبجکت‌های نسخهٔ قبل وارد ساخت نشوند.

تمام هدرها و سورس‌ها در repo نگهداری می‌شوند. هر سه پوشهٔ برند باید کنار repo بمانند.
برای ساخت نسخهٔ مانیتور در ویژوال استودیو فایل زیر را باز کنید و Debug یا Release را انتخاب کنید.

    brand_monitor/IDE_VS/PosApp.sln

در Developer Command Prompt از ریشهٔ پروژه هم می‌توانید این فرمان‌ها را اجرا کنید.

    brand_monitor\build_system\make\build.cmd Debug
    brand_monitor\build_system\make\build.cmd Release

برای CMake و Meson یکی از این دو دستور را اجرا کنید.

    brand_monitor\build_system\cmake\build.cmd Debug
    brand_monitor\build_system\meson\build.cmd Debug

هر روش پوشهٔ خروجی مستقل دارد. [راهنمای ساخت مانیتور](brand_monitor/build_system/README.fa.md) شامل پیش‌نیازها، مسیر خروجی، تنظیمات Visual Studio و آزمون بدون SDK است.

برای تست‌های میزبان از داخل repo اجرا کنید.

    python3 tests/architecture/check_layers.py
    python3 tests/architecture/check_c89.py
    sh tests/architecture/check.sh
    sh tests/hps/check_iso8583_engine.sh
    sh tests/run_venon.sh

ورک‌اسپیس‌های نیولند و پرولین در این مرحله با GNU Make و GCC روی لینوکس کتابخانهٔ مشترک را می‌سازند.
هر دو از repo/build/shared.mk استفاده می‌کنند. برای ساخت فایل قابل نصب باید PAL، راه‌اندازی، لینک و بسته‌بندی هر دستگاه اضافه شود.

    make -C brand_newland/build CONFIG=Debug
    make -C brand_prolin/prolin_newapp CONFIG=Release

فایل libshared.a در out هر ورک‌اسپیس قرار می‌گیرد. موقع استفاده از کامپایلر دیگر ابتدا make clean همان ورک‌اسپیس را اجرا کنید.

## بررسی سازگاری پیام‌ها

آزمون `tests/run_venon.sh` از داده‌های مصنوعی ثابت استفاده می‌کند. برای ۲۱ درخواست به ترتیب جدول `check_all_routes`، مقدار SHA-256 بایت‌های درخواست شامل MAC با مقادیر ثبت‌شده از نسخهٔ تأییدشدهٔ قبلی در `tests/ecd/request_sha256.txt` مقایسه می‌شود. در صورت تغییر خروجی، نخست علت تغییر را در دادهٔ آزمایش و قرارداد سوئیچ بررسی کنید. این بررسی مستقل از تست رفت‌وبرگشت پیام است.

تست‌های میزبان با GCC اجرا می‌شوند. بررسی نهایی ترمینال به SDK، کامپایلر arm-elf-gcc 4.1.0 و سوئیچ آزمایشی نیاز دارد.
