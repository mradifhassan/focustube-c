/*
 * One Hour Classroom — built-in catalog seed.
 *
 * Edit the videos and playlists below to add or change content.
 * Thumbnails are derived from the video ids and channel metadata is
 * inherited from the ft_channel_seed_one_hour_classroom record at the bottom of
 * this file. See src/catalog_data/README.md for the data format.
 */

#include "catalog_data.h"

static const FtVideoSeed videos[] = {
    FT_SEED_VIDEO("swG5gw9LRTg", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-1আধানের কোয়ন্টায়ন/Charge & Quantization", "8:35",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: আধানের কোয়ন্টায়ন/Charge & Quantization\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Rr245VqcQ4w", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-2 কুলম্ব এর সূত্র Coulomb's Law", "22:57",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: কুলম্ব এর সূত্র Coulomb's Law\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("EztmdoZlUo8", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-3 তড়িৎ প্রাবল্য / Electric Intensity", "44:13",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-3\n"
                  "Subject: Physics\n"
                  "Topic: তড়িৎ প্রাবল্য / Electric Intensity\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("MMijlM_H8QY", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-4 তড়িৎ বিভব \\ Electric Potential", "28:39",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: তড়িৎ বিভব \\ Electric Potential\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("sC452G4iMMs", "Physics 2nd Chap-2  স্থির তড়িৎ Static Electricity Theory Part-5  গোলকের জন্য তড়িৎ প্রাবল্য ও বিভব", "17:25",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-5\n"
                  "Subject: Physics\n"
                  "Topic: গোলকের জন্য তড়িৎ প্রাবল্য ও বিভব\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Klcv-lNpNwg", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-6  বিভব/Potential Related Math Concept", "17:30",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-6\n"
                  "Subject: Physics\n"
                  "Topic: বিভব/Potential Related Math Concept\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("5vTskSdl2d4", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-7 তড়িৎ দ্বিমেরূ / Electric Dipole Theory", "23:31",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-7\n"
                  "Subject: Physics\n"
                  "Topic: তড়িৎ দ্বিমেরূ / Electric Dipole Theory\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("NFtSYeXEHyg", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-8  তড়িৎ দ্বিমেরূ/Dipole  ও বিভব সম্পর্ক", "7:50",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-8\n"
                  "Subject: Physics\n"
                  "Topic: তড়িৎ দ্বিমেরূ/Dipole  ও বিভব সম্পর্ক\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("MNZrUJZxsv0", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-9 তড়িৎ দ্বিমেরূর লম্ব সমদ্বিখন রাশিমালা", "25:51",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-9\n"
                  "Subject: Physics\n"
                  "Topic: তড়িৎ দ্বিমেরূর লম্ব সমদ্বিখন রাশিমালা\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Bd0KOmxyWZ4", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-10 ধারকত্ব ও ধারকের সমবায় / Capacitor", "21:56",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-10\n"
                  "Subject: Physics\n"
                  "Topic: ধারকত্ব ও ধারকের সমবায় / Capacitor\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("6p2iHITZeu0", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-11 তুল্য ধারকত্ব/Equivalent Capacitance", "8:54",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-11\n"
                  "Subject: Physics\n"
                  "Topic: তুল্য ধারকত্ব/Equivalent Capacitance\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("I16WBSPhJMI", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-12 ধারকের শক্তি / Energy of Capacitance", "21:56",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-12\n"
                  "Subject: Physics\n"
                  "Topic: ধারকের শক্তি / Energy of Capacitance\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("qvR_MzYTfvg", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-13 চৌম্বক ফ্লাস্ক ও গাউসের/Gauss's Law", "17:29",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-13\n"
                  "Subject: Physics\n"
                  "Topic: চৌম্বক ফ্লাস্ক ও গাউসের/Gauss's Law\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("DA-V_CjPwzQ", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity Theory Part-14 কুলম্ব থেকে গাউসের সূত্র", "13:58",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-14\n"
                  "Subject: Physics\n"
                  "Topic: কুলম্ব থেকে গাউসের সূত্র\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("OepmNomqxs0", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity TheoryPart-15  গাউসের সূত্রের ব্যবহার - 1", "33:21",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-15\n"
                  "Subject: Physics\n"
                  "Topic: গাউসের সূত্রের ব্যবহার - 1\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("a7soO4Jf4Yg", "Physics 2nd Chap-2  স্থির তড়িৎ Static Electricity TheoryPart-16 গাউসের সূত্রের ব্যবহার - 2", "19:18",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-16\n"
                  "Subject: Physics\n"
                  "Topic: গাউসের সূত্রের ব্যবহার - 2\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("fp4OOCjk-e4", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity MathPart-1 কুলম্ব সূত্র ও তড়িৎ প্রাবল্যের Math", "12:43",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-1\n"
                  "Subject: Physics\n"
                  "Topic: কুলম্ব সূত্র ও তড়িৎ প্রাবল্যের Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("QPC_jlYw-34", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity MathPart-2 কুলম্ব সূত্র ও তড়িৎ প্রাবল্যের Math", "12:36",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-2\n"
                  "Subject: Physics\n"
                  "Topic: কুলম্ব সূত্র ও তড়িৎ প্রাবল্যের Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("MYy6w4dvqoM", "Physics 2nd Chap-2  স্থির তড়িৎ Static Electricity Math Part-3 কুলম্ব সূত্র ও তড়িৎ প্রাবল্যের Math", "23:54",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-3\n"
                  "Subject: Physics\n"
                  "Topic: কুলম্ব সূত্র ও তড়িৎ প্রাবল্যের Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("8Djuagzvz18", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity  MathPart-4  কুলম্ব সূত্র ও তড়িৎ প্রাবল্যের Math", "19:15",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-4\n"
                  "Subject: Physics\n"
                  "Topic: কুলম্ব সূত্র ও তড়িৎ প্রাবল্যের Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("A4n8pNoCQuE", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity MathPart-5 ধারক(Capacitor) ও ধারকত্বের Math Problem", "7:56",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-5\n"
                  "Subject: Physics\n"
                  "Topic: ধারক(Capacitor) ও ধারকত্বের Math Problem\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("WKiPG9fjIIs", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity MathPart-6 ধারক(Capacitor) ও ধারকত্বের Math Problem", "16:30",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-6\n"
                  "Subject: Physics\n"
                  "Topic: ধারক(Capacitor) ও ধারকত্বের Math Problem\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("5WSLfplktU0", "Physics 2nd Chap-2 স্থির তড়িৎ Static Electricity  MathPart-7 বিভ(Potential) ও তড়িৎ প্রাবল্যের Math", "12:45",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-7\n"
                  "Subject: Physics\n"
                  "Topic: বিভ(Potential) ও তড়িৎ প্রাবল্যের Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Di-fHNrW69Y", "Physics 2nd Chap-4 TheoryPart-1 চৌম্বকক্ষেত্রে গতিশীল আধানের উপর বল Magnetic Force on Moving Charge", "25:15",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: চৌম্বকক্ষেত্রে গতিশীল আধানের উপর বল Magnetic Force on Moving Charge\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("DzAkOUu5cAk", "Physics 2nd Chap-4 TheoryPart-2 বিয়ো স্যাভার সূত্র | Biot Savart's Law", "34:01",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: বিয়ো স্যাভার সূত্র | Biot Savart's Law\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("JmtPPBULB7U", "Physics 2nd Chap-4 TheoryPart-3 তড়িৎবাহী তারের উপর চৌম্বক বল Magnetic force on current carrying wire", "21:49",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-3\n"
                  "Subject: Physics\n"
                  "Topic: তড়িৎবাহী তারের উপর চৌম্বক বল Magnetic force on current carrying wire\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("72tUMfnLG_k", "Physics 2nd Chap-4 TheoryPart-4  তড়িৎবাহী দুটি সান্তরাল পরিবাহীর মধ্যে বল", "25:05",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: তড়িৎবাহী দুটি সান্তরাল পরিবাহীর মধ্যে বল\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("iBEagDBI7Cw", "Physics 2nd Chap-4 TheoryPart-5 হল প্রভাব | Hall Effect", "20:39",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-5\n"
                  "Subject: Physics\n"
                  "Topic: হল প্রভাব | Hall Effect\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("7L7wi-8CBBE", "Physics 2nd Chap-4 TheoryPart-6 চৌম্বকক্ষেত্রে কুন্ডলীতে টর্ক | Torque on a coil in a Magnetic Field", "27:09",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-6\n"
                  "Subject: Physics\n"
                  "Topic: চৌম্বকক্ষেত্রে কুন্ডলীতে টর্ক | Torque on a coil in a Magnetic Field\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("HfOQL-QnTtk", "Physics 2nd Chap-4 TheoryPart-7  ইলেক্ট্রন ঘূর্ননের জন্য চৌম্বকক্ষেত্র Magnetic Field for electron", "12:07",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-7\n"
                  "Subject: Physics\n"
                  "Topic: ইলেক্ট্রন ঘূর্ননের জন্য চৌম্বকক্ষেত্র Magnetic Field for electron\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("nZ5i5x0QZNo", "Physics 2nd Chap-4 TheoryPart-8  চৌম্বক ডোমেইন | Magnetic Domain", "18:35",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-8\n"
                  "Subject: Physics\n"
                  "Topic: চৌম্বক ডোমেইন | Magnetic Domain\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("WCAiMzOVahg", "Physics 2nd Chap-4 TheoryPart-9 পৃথিবীর চৌম্বকত্ব | Earth Magnetism, Component of Earth Magnet", "17:03",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-9\n"
                  "Subject: Physics\n"
                  "Topic: পৃথিবীর চৌম্বকত্ব | Earth Magnetism, Component of Earth Magnet\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ysP7UN8TNsM", "Physics 2nd Chap-4 TheoryPart-10  বিচ্যূতি, বিনতি Declination, inclination", "19:47",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-10\n"
                  "Subject: Physics\n"
                  "Topic: বিচ্যূতি, বিনতি Declination, inclination\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ht3OqNBndNk", "Physics 2nd Chapter-4  TheoryPart-11 হিস্টেরেসিস লুপ, কঠিন ও কোমল চৌম্বক পদার্থ | Hysteresis Loop", "19:54",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-11\n"
                  "Subject: Physics\n"
                  "Topic: হিস্টেরেসিস লুপ, কঠিন ও কোমল চৌম্বক পদার্থ | Hysteresis Loop\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("CCw8XZNnrrc", "Physics 2nd Chap-4  MathPart-1 কুন্ডলীর কেন্দ্রে চৌম্বকক্ষেত্র  সংক্রান্ত Math", "14:34",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Math Part-1\n"
                  "Subject: Physics\n"
                  "Topic: কুন্ডলীর কেন্দ্রে চৌম্বকক্ষেত্র  সংক্রান্ত Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("6eWsxFIGJCg", "Physics 2nd Chap-4  MathPart-2 চৌম্বকক্ষেত্রে কুন্ডলীতে টর্ক এর Math Torque on a coil", "15:04",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Math Part-2\n"
                  "Subject: Physics\n"
                  "Topic: চৌম্বকক্ষেত্রে কুন্ডলীতে টর্ক এর Math Torque on a coil\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("xP7QnNMc0mk", "Physics 2nd Chap-4 MathPart-3 চৌম্বকক্ষেত্রে কুন্ডলীতে টর্ক এর Math | Torque on a coil", "15:49",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Math Part-3\n"
                  "Subject: Physics\n"
                  "Topic: চৌম্বকক্ষেত্রে কুন্ডলীতে টর্ক এর Math | Torque on a coil\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("hdwrcosfoT0", "Physics 2nd Chap-4  MathPart-4 পাশাপাশি সমান্তরাল তারের মধ্যে চৌম্বকক্ষেত্র এর Math", "14:54",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Math Part-4\n"
                  "Subject: Physics\n"
                  "Topic: পাশাপাশি সমান্তরাল তারের মধ্যে চৌম্বকক্ষেত্র এর Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ec6Muyl7i9M", "Physics 2nd Chap-4 MathPart-5 কুন্ডলীত ও সোজা তারে চৌম্বকক্ষেত্রে সংক্রান্ত Math", "20:28",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Math Part-5\n"
                  "Subject: Physics\n"
                  "Topic: কুন্ডলীত ও সোজা তারে চৌম্বকক্ষেত্রে সংক্রান্ত Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("XWS0LOr4Za8", "Physics 2nd Chap-4 MathPart-6 পাশাপাশি সমান্তরাল তারের মধ্যে চৌম্বকক্ষেত্রে এর Math", "13:09",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Math Part-6\n"
                  "Subject: Physics\n"
                  "Topic: পাশাপাশি সমান্তরাল তারের মধ্যে চৌম্বকক্ষেত্রে এর Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("IXtgU0VTbuU", "Physics 2nd Chap-5 Theorypart-1 চৌম্বক ফ্লাক্স, আবিষ্ট তড়িচ্চালক শক্তি Magnetic Flux, Induced EMF", "17:05",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: চৌম্বক ফ্লাক্স, আবিষ্ট তড়িচ্চালক শক্তি Magnetic Flux, Induced EMF\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("4s2D8mCeKf4", "Physics 2nd Chap-5  Theory part-2  ফ্যারাডের সূত্র Farady's Law of  Electromagnetic Induction", "14:15",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: ফ্যারাডের সূত্র Farady's Law of  Electromagnetic Induction\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("JLzdm47-SuQ", "Physics 2nd Chap-5  Theory part-3 লেঞ্জের  সূত্র | Lenz's Law", "10:38",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Theory Part-3\n"
                  "Subject: Physics\n"
                  "Topic: লেঞ্জের  সূত্র | Lenz's Law\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("X3mm0d1jm3c", "Physics 2nd Cha-5  Theory part-4 স্বকীয় আবেশওপারস্পরিক আবেশ | Self and Mutual Induction", "20:12",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: স্বকীয় আবেশওপারস্পরিক আবেশ | Self and Mutual Induction\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("XYAFEeOJAz4", "Physics 2nd Chap-5  Theory part-5 ট্রান্সফরমার Transformer", "13:28",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Theory Part-5\n"
                  "Subject: Physics\n"
                  "Topic: ট্রান্সফরমার Transformer\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("PJ_XzIIya1E", "Physics 2nd Chap-5  Theory part-6 দিক পরিবর্তী প্রবাহ Alternating Current", "16:24",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Theory Part-6\n"
                  "Subject: Physics\n"
                  "Topic: দিক পরিবর্তী প্রবাহ Alternating Current\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("WuEG1qtmACk", "Physics 2nd Chap-5 Theory part-7 অর্ধচক্রের গড়মান, পূর্নচক্রের RMS মান Average Value for Half Cycle", "24:04",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Theory Part-7\n"
                  "Subject: Physics\n"
                  "Topic: অর্ধচক্রের গড়মান, পূর্নচক্রের RMS মান Average Value for Half Cycle\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ND5chjMjP2c", "Physics 2nd Chap-5 Theory part-8 অর্ধচক্রের জন্য গড়মান, পূর্নচক্রের জন্য RMS মানের মধ্যে সম্পর্ক", "2:50",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Theory Part-8\n"
                  "Subject: Physics\n"
                  "Topic: অর্ধচক্রের জন্য গড়মান, পূর্নচক্রের জন্য RMS মানের মধ্যে সম্পর্ক\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("hRnMdfoFPvQ", "Physics 2nd Chap-5  Math part-1 ট্রান্সফরমার  এর গানিতিক সমস্যা Mathematical Problem of Transformer", "5:56",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Math Part-1\n"
                  "Subject: Physics\n"
                  "Topic: ট্রান্সফরমার  এর গানিতিক সমস্যা Mathematical Problem of Transformer\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("0O4a-FhfyCY", "Physics 2nd Chap-5  Math part-2 ট্রান্সফরমার এর গানিতিক সমস্যা Mathmatical Problem of Transformer", "11:54",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Math Part-2\n"
                  "Subject: Physics\n"
                  "Topic: ট্রান্সফরমার এর গানিতিক সমস্যা Mathmatical Problem of Transformer\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("UaNXW_RjhiM", "Physics 2nd Chap-5  Math part-3 ট্রান্সফরমার ও দিক পরিবর্তী প্রবাহ এর Mathematical Problem", "8:07",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Math Part-3\n"
                  "Subject: Physics\n"
                  "Topic: ট্রান্সফরমার ও দিক পরিবর্তী প্রবাহ এর Mathematical Problem\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("hrT5PA6T_B4", "Physics 2nd Chap-5  Math part-4 AC ও DC এর গানিতিক সমস্যা", "10:15",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Math Part-4\n"
                  "Subject: Physics\n"
                  "Topic: AC ও DC এর গানিতিক সমস্যা\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("zc24I-XHMTY", "Physics 2nd Chap-5 Math part-5 চৌম্বক ফ্লাক্স এর গানিতিক সমস্যা Mathmatical Problem of Magnetic Flux", "8:21",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Math Part-5\n"
                  "Subject: Physics\n"
                  "Topic: চৌম্বক ফ্লাক্স এর গানিতিক সমস্যা Mathmatical Problem of Magnetic Flux\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("XaHE-ZRLyp4", "Physics 2nd Chap-5 Math part-6 অর্ধচক্রের গড়মান, পূর্নচক্রের RMS  মান  এর Mathematical Problem", "4:16",
                  "Video Title: Physics\n"
                  "Lecture: Chap-5 Math Part-6\n"
                  "Subject: Physics\n"
                  "Topic: অর্ধচক্রের গড়মান, পূর্নচক্রের RMS  মান  এর Mathematical Problem\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("tX4S37bq6HA", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান TheoryPart-1আলোর প্রতিফলন সূত্র, Reflection of Light Law", "6:23",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: আলোর প্রতিফলন সূত্র, Reflection of Light Law\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("vWWqJjL5l2g", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান TheoryPart-2 প্রতিসরন, প্রতিসরনাঙ্ক, Refraction, Refractive", "10:32",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: প্রতিসরন, প্রতিসরনাঙ্ক, Refraction, Refractive\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ZTSAd0pZVvk", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান TheoryPart-3 তিনটি মাধ্যমের জন্য আলোর প্রতিসরন,প্রতিসরনাঙ্ক", "9:35",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-3\n"
                  "Subject: Physics\n"
                  "Topic: তিনটি মাধ্যমের জন্য আলোর প্রতিসরন,প্রতিসরনাঙ্ক\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("wUqx8T67oIA", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান TheoryPart-4 প্রিজম এর সূত্র Prism Laws", "14:42",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: প্রিজম এর সূত্র Prism Laws\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("QvRiYTkM1wo", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান Theory Part-6 কৌনিক বিচ্ছুরন ও বিচ্ছুরন ক্ষমতা", "6:10",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-6\n"
                  "Subject: Physics\n"
                  "Topic: কৌনিক বিচ্ছুরন ও বিচ্ছুরন ক্ষমতা\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("moKifQ36x4c", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান Theory Part-7 লেন্স, ফোকাস, আলোক কেন্দ্র, Lens", "12:41",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-7\n"
                  "Subject: Physics\n"
                  "Topic: লেন্স, ফোকাস, আলোক কেন্দ্র, Lens\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("64OkHGiq9Fw", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান Theory Part -8 গোলীয় পৃষ্ঠে প্রতিসরন,Refraction on Sphere", "16:14",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-8\n"
                  "Subject: Physics\n"
                  "Topic: গোলীয় পৃষ্ঠে প্রতিসরন,Refraction on Sphere\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("vGmD926gdjE", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান Theory Part-9 লেন্স তৈরির সমীকরন  Lens Maker Equation", "15:39",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-9\n"
                  "Subject: Physics\n"
                  "Topic: লেন্স তৈরির সমীকরন  Lens Maker Equation\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("exIZMYGGJS0", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান Theory Part-10 লেন্স তৈরির সমীকরন,Math Lens Maker Equation", "7:48",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-10\n"
                  "Subject: Physics\n"
                  "Topic: লেন্স তৈরির সমীকরন,Math Lens Maker Equation\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("xPci6O6KQUI", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান TheoryPart-11 লেন্সে রশ্মি চিত্র  Ray Diagram in Lens", "7:25",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-11\n"
                  "Subject: Physics\n"
                  "Topic: লেন্সে রশ্মি চিত্র  Ray Diagram in Lens\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("YyN7kgvtnpI", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান TheoryPart-12 লেন্স বিবর্ধন. ক্ষমতা Magnification of Lens", "11:16",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-12\n"
                  "Subject: Physics\n"
                  "Topic: লেন্স বিবর্ধন. ক্ষমতা Magnification of Lens\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("H4uM4ll2ZQQ", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান Theory Part-13 সরল অনুবীক্ষন যন্ত্র / Simple Microscope", "13:11",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-13\n"
                  "Subject: Physics\n"
                  "Topic: সরল অনুবীক্ষন যন্ত্র / Simple Microscope\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("FA_eIOWrQUk", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান Theory Part -14]জটিল অনুবীক্ষন/Complex Microscope with Exp)", "31:48",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-14\n"
                  "Subject: Physics\n"
                  "Topic: জটিল অনুবীক্ষন/Complex Microscope with Exp)\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("uMdFiAKong0", "Physics 2nd Chap-6 জ্যামিতিক আলোকবিজ্ঞান Theory Part-15 দূরবীক্ষন যন্ত্র | Telescope", "28:01",
                  "Video Title: Physics\n"
                  "Lecture: Chap-6 Theory Part-15\n"
                  "Subject: Physics\n"
                  "Topic: দূরবীক্ষন যন্ত্র | Telescope\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("pTYH2w7VvDY", "Physics 2nd Chap-7 TheoryPart-1 তাড়িতচৌম্বক তরঙ্গের ধর্ম ও বৈশিষ্ট্য Propertry of EletromagneticWave", "12:02",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: তাড়িতচৌম্বক তরঙ্গের ধর্ম ও বৈশিষ্ট্য Propertry of EletromagneticWave\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Ahv5sM44Yc0", "Physics 2nd Chap -7 Theory Part-2  পয়েন্টিং ভেক্টর Pointing Vector", "4:05",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: পয়েন্টিং ভেক্টর Pointing Vector\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("iNQri1sbafU", "Physics 2nd Chap-7 Theory Part-3  তরঙ্গমুখ, হাইগেন নীতি Wave Front, Huygens Principle", "10:35",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-3\n"
                  "Subject: Physics\n"
                  "Topic: তরঙ্গমুখ, হাইগেন নীতি Wave Front, Huygens Principle\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("pR8rgdS-QNQ", "Physics 2nd Chap-7 Theory Part-4  ব্যতিচার,গঠনমূলক,ধ্বংসাত্বক ব্যতিচার, Interference", "27:55",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: ব্যতিচার,গঠনমূলক,ধ্বংসাত্বক ব্যতিচার, Interference\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Me-WClTX3gs", "Physics 2nd Chap-7 Theory Part-5  ব্যতিচার ও ডোরা প্রস্থ Interference, Formula of Fringe Width", "15:47",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-5\n"
                  "Subject: Physics\n"
                  "Topic: ব্যতিচার ও ডোরা প্রস্থ Interference, Formula of Fringe Width\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Yp5YaJCmmqc", "Physics 2nd Chap-7 Theory Part-6  অপবর্তন | Defraction", "17:59",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-6\n"
                  "Subject: Physics\n"
                  "Topic: অপবর্তন | Defraction\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("2EwElIyvyys", "Physics 2nd Chap-7 Theory Part-7  অপবর্তন গ্রেটিং | Defraction Grating", "13:41",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-7\n"
                  "Subject: Physics\n"
                  "Topic: অপবর্তন গ্রেটিং | Defraction Grating\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("W5HlbKZv5ig", "Physics 2nd Chap-7 Theory Part-8 সমবর্তিত আলো, ব্রূস্টারের সূত্র, Polirization of Light, Bruster Law", "14:06",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-8\n"
                  "Subject: Physics\n"
                  "Topic: সমবর্তিত আলো, ব্রূস্টারের সূত্র, Polirization of Light, Bruster Law\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("xIx718RNFSo", "Physics 2nd Chap-7 Math Part-1  ব্যতিচার এর গানিতিক সমস্যা, Mathmatical problem of Interference", "16:54",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Math Part-1\n"
                  "Subject: Physics\n"
                  "Topic: ব্যতিচার এর গানিতিক সমস্যা, Mathmatical problem of Interference\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("DrLOoPVSxyI", "Physics 2nd Chap-7 Math Part-2  ব্যতিচার এর গানিতিক সমস্যা, Mathmatical problem of Interference", "13:50",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Math Part-2\n"
                  "Subject: Physics\n"
                  "Topic: ব্যতিচার এর গানিতিক সমস্যা, Mathmatical problem of Interference\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("v8WXH7a6GZM", "Physics 2nd Chap-7 Math Part-3 অপবর্তনDefraction এর গানিতিক সমস্যা Mathmatical problem of Defraction", "13:54",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Math Part-3\n"
                  "Subject: Physics\n"
                  "Topic: অপবর্তনDefraction এর গানিতিক সমস্যা Mathmatical problem of Defraction\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("1Wzeedr4upM", "Physics 2nd Chap-7 Math Part-4 ব্যতিচার এর গানিতিক সমস্যা Mathmatical problem of Interference", "18:35",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Math Part-4\n"
                  "Subject: Physics\n"
                  "Topic: ব্যতিচার এর গানিতিক সমস্যা Mathmatical problem of Interference\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("2_8-pz-IfG4", "Physics 2nd Chap-7 Math Part-5 অপবর্তন/Defraction গানিতিক সমস্যা Mathmatical problem of Defractio", "13:04",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Math Part-5\n"
                  "Subject: Physics\n"
                  "Topic: অপবর্তন/Defraction গানিতিক সমস্যা Mathmatical problem of Defractio\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("wz5w-pPsmj8", "Physics 2nd Chap-9 পরমানুর গঠন TheoryPart-1রাাদারফোর্ড ও নীলস বোর মডেল | Rutherford and Neils Bohr", "5:41",
                  "Video Title: Physics\n"
                  "Lecture: Chap-9 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: রাাদারফোর্ড ও নীলস বোর মডেল | Rutherford and Neils Bohr\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Sa65WuwmBrg", "Physics 2nd Chap-9 TheoryPart-2 কক্ষপথের ব্যসার্ধ ও ইলেক্ট্রনের শক্তি,Orbit Radius,Electron's Energy", "19:36",
                  "Video Title: Physics\n"
                  "Lecture: Chap-9 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: কক্ষপথের ব্যসার্ধ ও ইলেক্ট্রনের শক্তি,Orbit Radius,Electron's Energy\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("9_k4Nw5120E", "Physics 2nd Chap-9 TheoryPart-3 তেজষ্ক্রিয়তার সূত্র, অর্ধায়ু, গড়জীবন | Decay Law, Half Life,Avg Life", "20:32",
                  "Video Title: Physics\n"
                  "Lecture: Chap-9 Theory Part-3\n"
                  "Subject: Physics\n"
                  "Topic: তেজষ্ক্রিয়তার সূত্র, অর্ধায়ু, গড়জীবন | Decay Law, Half Life,Avg Life\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("2qq8E8OACBU", "Physics 2nd Chap-9 TheoryPart-4 ভরত্রূটি, বন্ধনশক্তি | Mass Defect, Bonding Energy With example Math", "16:33",
                  "Video Title: Physics\n"
                  "Lecture: Chap-9 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: ভরত্রূটি, বন্ধনশক্তি | Mass Defect, Bonding Energy With example Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ODKOMNmz_k8", "Physics 2nd Chap-9 TheoryPart-5 নিউক্লয়ার বিক্রিয়া | Nuclear Reaction", "16:23",
                  "Video Title: Physics\n"
                  "Lecture: Chap-9 Theory Part-5\n"
                  "Subject: Physics\n"
                  "Topic: নিউক্লয়ার বিক্রিয়া | Nuclear Reaction\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("uVh7vBquEh4", "Physics 2nd Chap-9 MathPart-1 তেজষ্ক্রিয়তার সূত্র, অর্ধায়ু, গড়জীবন/Decay Law, Half life, Math prob", "11:00",
                  "Video Title: Physics\n"
                  "Lecture: Chap-9 Math Part-1\n"
                  "Subject: Physics\n"
                  "Topic: তেজষ্ক্রিয়তার সূত্র, অর্ধায়ু, গড়জীবন/Decay Law, Half life, Math prob\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("PqXEAjb173s", "Physics 2nd Chap-9 MathPart-2 তেজষ্ক্রিয়তার সূত্র, অর্ধায়ু, গড়জীবন এর গানিতিক সমস্যা", "17:08",
                  "Video Title: Physics\n"
                  "Lecture: Chap-9 Math Part-2\n"
                  "Subject: Physics\n"
                  "Topic: তেজষ্ক্রিয়তার সূত্র, অর্ধায়ু, গড়জীবন এর গানিতিক সমস্যা\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("aZHiPG037J4", "Physics 2nd Chap-9 MathPart-3 তেজষ্ক্রিয়তার সূত্র, অর্ধায়ু, গড়জীবন এর গানিতিক সমস্যা", "11:47",
                  "Video Title: Physics\n"
                  "Lecture: Chap-9 Math Part-3\n"
                  "Subject: Physics\n"
                  "Topic: তেজষ্ক্রিয়তার সূত্র, অর্ধায়ু, গড়জীবন এর গানিতিক সমস্যা\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("1ezoJ17gWN8", "Physics 2nd Chap-9 MathPart-4তেজষ্ক্রিয়তার সূত্র, অর্ধায়ু, গড়জীবন এর গানিতিক সমস্যা", "12:24",
                  "Video Title: Physics\n"
                  "Lecture: Chap-9 Math Part-4\n"
                  "Subject: Physics\n"
                  "Topic: তেজষ্ক্রিয়তার সূত্র, অর্ধায়ু, গড়জীবন এর গানিতিক সমস্যা\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("OTqhkJHKb9o", "Physics 2nd Chap-9 MathPart-5 ভরত্রূটি, বন্ধনশক্তি | Mass defect, Bonding Energy এর Math problem", "17:36",
                  "Video Title: Physics\n"
                  "Lecture: Chap-9 Math Part-5\n"
                  "Subject: Physics\n"
                  "Topic: ভরত্রূটি, বন্ধনশক্তি | Mass defect, Bonding Energy এর Math problem\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("D4KV-ZWtUHI", "Physics 2nd Chap-9 Math-Part-6 ভরত্রূটি, বন্ধনশক্তি | Mass defect, Bonding Energy এর Math problem", "13:37",
                  "Video Title: Physics\n"
                  "Lecture: Chap-9 Math Part-6\n"
                  "Subject: Physics\n"
                  "Topic: ভরত্রূটি, বন্ধনশক্তি | Mass defect, Bonding Energy এর Math problem\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("tyRQiNRXXlI", "Physics 2nd Chap-9 MathPart-6 ভরত্রূটি, বন্ধনশক্তি | Mass defect, Bonding Energy এর Math problem", "13:37",
                  "Video Title: Physics\n"
                  "Lecture: Chap-9 Math Part-6\n"
                  "Subject: Physics\n"
                  "Topic: ভরত্রূটি, বন্ধনশক্তি | Mass defect, Bonding Energy এর Math problem\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("vIK1KcJoGzQ", "Physics 2nd Chapter-10 Semi Conductor Theory part-1 ব্যন্ড তত্ব Band Theory", "7:29",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: ব্যন্ড তত্ব Band Theory\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("T556frL8COk", "Physics-2nd Chapter-10 Semi Conductor Theory part -2 পরিবাহক, অর্ধপরিবাহক,অন্তরক |Conductor, Semi", "7:49",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: পরিবাহক, অর্ধপরিবাহক,অন্তরক |Conductor, Semi\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("jjeC1IRKnmk", "Physics 2nd Chapter-10 Semi Conductor Theory part -3 P type ও N type অর্ধপরিবাহী/Semiconductor", "11:35",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-3\n"
                  "Subject: Physics\n"
                  "Topic: P type ও N type অর্ধপরিবাহী/Semiconductor\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("OZeXFYDaQec", "Physics 2nd Chapter-10 Semi Conductor Theory part-4 ডায়োট, সম্মুখী,বিমুখী ঝোকDiod, Forward & Reverse", "15:14",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: ডায়োট, সম্মুখী,বিমুখী ঝোকDiod, Forward & Reverse\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("IQ93GBVbzSU", "Physics 2nd Chapter-10 Semi Conductor Theory part-5  ডায়োট সার্কিট | Diode Circuit explained", "8:18",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-5\n"
                  "Subject: Physics\n"
                  "Topic: ডায়োট সার্কিট | Diode Circuit explained\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("3YdhP96JH2I", "Physics 1st Paper Chapter 2  Vector Theory Part 1 রাশি Quantity", "5:50",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: রাশি Quantity\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("G2YgziY-S8k", "Physics 1st Chapter 2 Vector [Theory Part 2] বিভিন্ন প্রকার ভেক্টর(Different types of Vector)", "12:02",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: বিভিন্ন প্রকার ভেক্টর(Different types of Vector)\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("rk9mdi0AM4o", "Physics 1st Chapter 2  Vector Theory Part 4 সামান্তরিক সূত্র গানিতিক উদাহরন Parallelogram Law", "15:40",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: সামান্তরিক সূত্র গানিতিক উদাহরন Parallelogram Law\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("h2fZjSpnRFc", "Physics 1st Cahpter-2 Vector Theory Part-5 ভেক্টর উপাংশ with Math Examples [Vector Component]", "21:10",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-5\n"
                  "Subject: Physics\n"
                  "Topic: ভেক্টর উপাংশ with Math Examples [Vector Component]\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("PiEMxud--Hg", "Physics 1st Cahp-2  Vector Theory Part 6-ভেক্টর উপাংশের ব্যবহার  [Vector Component Application]", "7:38",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-6\n"
                  "Subject: Physics\n"
                  "Topic: ভেক্টর উপাংশের ব্যবহার  [Vector Component Application]\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("sjYcUQa4kJw", "Physics1st Chap-2 Vector Theory Part-7 ত্রিমাত্রিক ভেক্টর প্রকাশ, একক ভেক্টর[Three Dimention vector]", "22:22",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-7\n"
                  "Subject: Physics\n"
                  "Topic: ত্রিমাত্রিক ভেক্টর প্রকাশ, একক ভেক্টর[Three Dimention vector]\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Di9emi3gsoo", "Physics 1st Chap- 2  Vector Theory Part-8 ভেক্টর গুনফল, ডট গুনফল Dot, Cross Multiplication]", "21:48",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-8\n"
                  "Subject: Physics\n"
                  "Topic: ভেক্টর গুনফল, ডট গুনফল Dot, Cross Multiplication]\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Tm7ib5GihmE", "Physics 1st Chap- 2  Vector Theory Part-9  ক্রস গুনফল [Cross Multimlication of Vector", "30:19",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-9\n"
                  "Subject: Physics\n"
                  "Topic: ক্রস গুনফল [Cross Multimlication of Vector\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ceoN4qLu3GA", "Physics 1st Chap-2  Vector TheoryPart-10 ভেক্টর ক্যালকুলাস, Concept for Calculus", "17:58",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-10\n"
                  "Subject: Physics\n"
                  "Topic: ভেক্টর ক্যালকুলাস, Concept for Calculus\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("gHi7Zo-lfT0", "Physics 1st Chap-2  Vector Theory Part-11 ভেক্টর ক্যালকুলাস ডাইভারজেন্স  Vector Calculas, Divergence", "19:17",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Theory Part-11\n"
                  "Subject: Physics\n"
                  "Topic: ভেক্টর ক্যালকুলাস ডাইভারজেন্স  Vector Calculas, Divergence\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ZrvgcbQeOw8", "Physics1st Chap-2  Vector Math Part-1 নদী ও নৌকার সমস্যা Boat and Current Related Maths", "17:16",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-1\n"
                  "Subject: Physics\n"
                  "Topic: নদী ও নৌকার সমস্যা Boat and Current Related Maths\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("rRNuqcy4sb4", "Physics 1st Chap-2  Vector Math Part-2 নদী ও নৌকার সমস্যা Boat and Current Related Maths", "14:00",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-2\n"
                  "Subject: Physics\n"
                  "Topic: নদী ও নৌকার সমস্যা Boat and Current Related Maths\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("vqwAEU-naeQ", "Physics 1st Chap-2  Vector Math Part-3 নদী ও নৌকার সমস্যা Boat and Current Related Maths", "21:16",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-3\n"
                  "Subject: Physics\n"
                  "Topic: নদী ও নৌকার সমস্যা Boat and Current Related Maths\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("uXeWHZQzVaw", "Physics1st Chap-2  Vector Math Part-4 নদী ও নৌকার,বৃষ্টি ও ছাতার দিক Boat and Current,Umbrella", "15:24",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-4\n"
                  "Subject: Physics\n"
                  "Topic: নদী ও নৌকার,বৃষ্টি ও ছাতার দিক Boat and Current,Umbrella\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("UQ-iHTvRl08", "Physics 1st Chap-2  Vector Math Part-5 বৃষ্টি ও ছাতার দিক  সমস্যা  Rain and Umbrella Related Math", "15:41",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-5\n"
                  "Subject: Physics\n"
                  "Topic: বৃষ্টি ও ছাতার দিক  সমস্যা  Rain and Umbrella Related Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("922yOa_3B3I", "Physics 1st Chap-2  Vector Math Part-6 বৃষ্টি ও ছাতার দিক  Special সমস্যা  Rain and Umbrella", "21:40",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-6\n"
                  "Subject: Physics\n"
                  "Topic: বৃষ্টি ও ছাতার দিক  Special সমস্যা  Rain and Umbrella\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("jJb8yJJ2T2Y", "Physics 1st Chap-2  Vector Math Part-7 আপেক্ষিক বেগ সংক্রান্ত সমস্যা  Relative Velocity problem", "21:00",
                  "Video Title: Physics\n"
                  "Lecture: Chap-2 Math Part-7\n"
                  "Subject: Physics\n"
                  "Topic: আপেক্ষিক বেগ সংক্রান্ত সমস্যা  Relative Velocity problem\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("dsE4IltiCCU", "Physics 2nd Chap-3  চল তড়িৎ|Current Electricity Theory Part-1 জুলের তাপীয় সূত্র / Joules Law", "13:20",
                  "Video Title: Physics\n"
                  "Lecture: Chap-3 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: জুলের তাপীয় সূত্র / Joules Law\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("vHHpBrl0y0k", "Physics 2nd Chap-3  চল তড়ি|Current Electricity Theory Part 2 জুল ও ক্যালরির মধ্যে সম্পর্ক,", "7:28",
                  "Video Title: Physics\n"
                  "Lecture: Chap-3 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: জুল ও ক্যালরির মধ্যে সম্পর্ক,\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("hPcL8MMZYWY", "Physics 2nd Chap-3  চল তড়িৎ|Current Electricity  Theory Part-4  কিলোওয়াট ঘন্টা কি What is Kilowatt", "7:08",
                  "Video Title: Physics\n"
                  "Lecture: Chap-3 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: কিলোওয়াট ঘন্টা কি What is Kilowatt\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Im4WQdEgpNU", "Physics 2nd Chap-3 চল তড়িৎ Current Electricity|Theory Part-5 তড়িৎ কোষ, তড়িচ্চালক শক্তি,Electromotive", "8:57",
                  "Video Title: Physics\n"
                  "Lecture: Chap-3 Theory Part-5\n"
                  "Subject: Physics\n"
                  "Topic: তড়িৎ কোষ, তড়িচ্চালক শক্তি,Electromotive\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("IHIlE99x78I", "Physics 2nd Chap- 3  চল তড়িৎ Current Electricity|Theory Part-6  ওহম এর  সূত্র| Ohm's Law With maths", "28:06",
                  "Video Title: Physics\n"
                  "Lecture: Chap-3 Theory Part-6\n"
                  "Subject: Physics\n"
                  "Topic: ওহম এর  সূত্র| Ohm's Law With maths\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("DzhGwWBpFYU", "Physics 2nd Chap-3  চল তড়িৎ Current Electricity|Theory Part-9  কোষের সমবায় / Combination of Cell", "11:04",
                  "Video Title: Physics\n"
                  "Lecture: Chap-3 Theory Part-9\n"
                  "Subject: Physics\n"
                  "Topic: কোষের সমবায় / Combination of Cell\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("63H4QW24AaE", "Physics 2nd Chap-3   চল তড়িৎ Current Electricity  Math Part-1  রোধ ও রোধের বিভব সংক্রান্ত সমস্যা", "16:47",
                  "Video Title: Physics\n"
                  "Lecture: Chap-3 Math Part-1\n"
                  "Subject: Physics\n"
                  "Topic: রোধ ও রোধের বিভব সংক্রান্ত সমস্যা\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("1rBz8lySwe4", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা/Mechanics Theory Part 1 নিউটনের প্রথম সূত্র Newton's First Law", "5:19",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: নিউটনের প্রথম সূত্র Newton's First Law\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("i_p4R9UNd_8", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part 2 নিউটনের দ্বিতীয় সূত্র, ঘাত বল Newton's Second Law", "14:42",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: নিউটনের দ্বিতীয় সূত্র, ঘাত বল Newton's Second Law\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Q7d7NzDsmdw", "Physics1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part 3 নিউটনের প্রথম সূত্র ও দ্বিতীয় সূত্রের মধ্যে সম্পর্ক", "3:03",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-3\n"
                  "Subject: Physics\n"
                  "Topic: নিউটনের প্রথম সূত্র ও দ্বিতীয় সূত্রের মধ্যে সম্পর্ক\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Ty8ZdZXNOQU", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part 4 নিউটনের তৃতীয় সূত্র ও ভরবেগের নিত্যতা  Newton 3rd", "20:31",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: নিউটনের তৃতীয় সূত্র ও ভরবেগের নিত্যতা  Newton 3rd\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("84FGkqbG1xA", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part-5 নিউটনের তৃতীয় সূত্রের  ব্যবহর, রকেটের সূত্র,", "9:51",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-5\n"
                  "Subject: Physics\n"
                  "Topic: নিউটনের তৃতীয় সূত্রের  ব্যবহর, রকেটের সূত্র,\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("QgxbwCuN1OI", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part 6 নিউটনের তৃতীয় সূত্রের  ব্যবহর ঘোড়ার গাড়ি টানা", "10:32",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-6\n"
                  "Subject: Physics\n"
                  "Topic: নিউটনের তৃতীয় সূত্রের  ব্যবহর ঘোড়ার গাড়ি টানা\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("gh6kOvQQbrU", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part-7 জড়তার ভ্রামক ও চক্রগতির ব্যসার্ধ Moment of Inertia", "7:23",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-7\n"
                  "Subject: Physics\n"
                  "Topic: জড়তার ভ্রামক ও চক্রগতির ব্যসার্ধ Moment of Inertia\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("zCHKsvgQPok", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part-8 কৌনিক গতিশক্তি  Angular Kinetic energy with maths", "18:14",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-8\n"
                  "Subject: Physics\n"
                  "Topic: কৌনিক গতিশক্তি  Angular Kinetic energy with maths\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("yQ8ByTDXEhE", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part-9 দন্ডাকার বস্তুর জন্য জড়তার ভ্রামক ও চক্রগতির", "14:30",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-9\n"
                  "Subject: Physics\n"
                  "Topic: দন্ডাকার বস্তুর জন্য জড়তার ভ্রামক ও চক্রগতির\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("MZDJ2bCr3wo", "Physics1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part-10 বৃত্তাকার চাকতি ও সিলিন্ডারের জড়তার ভ্রামক Inertia", "23:19",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-10\n"
                  "Subject: Physics\n"
                  "Topic: বৃত্তাকার চাকতি ও সিলিন্ডারের জড়তার ভ্রামক Inertia\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("7S6W_54BwAs", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part-11 কৌনিক বেগ সংক্রান্ত তথ্য Angular Velocity", "27:29",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-11\n"
                  "Subject: Physics\n"
                  "Topic: কৌনিক বেগ সংক্রান্ত তথ্য Angular Velocity\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("OLf1vXqPPko", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part-12 কৌনিক ত্বরন সংক্রান্ত তথ্য Angular Acceleration", "11:57",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-12\n"
                  "Subject: Physics\n"
                  "Topic: কৌনিক ত্বরন সংক্রান্ত তথ্য Angular Acceleration\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("_w9ENnWWHrs", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part 13  কৌনিক ভরবেগ Angular Momentum", "20:50",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-13\n"
                  "Subject: Physics\n"
                  "Topic: কৌনিক ভরবেগ Angular Momentum\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("el9wDyTI028", "Physics 1st Chapter-4 নিউটনীয় বলবিদ্যা Theory Part-14  টর্ক Torque", "20:39",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-14\n"
                  "Subject: Physics\n"
                  "Topic: টর্ক Torque\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("cSwrp9PcneQ", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part-15  টর্ক ও কৌনিক ভরবেগ এর মধ্যে সম্পর্ক  Relation", "10:31",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-15\n"
                  "Subject: Physics\n"
                  "Topic: টর্ক ও কৌনিক ভরবেগ এর মধ্যে সম্পর্ক  Relation\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ALuR_vjbLPY", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part-16 কেন্দ্রমুখী ও কেন্দ্রবিমুখী বল Centripetal Force", "10:14",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-16\n"
                  "Subject: Physics\n"
                  "Topic: কেন্দ্রমুখী ও কেন্দ্রবিমুখী বল Centripetal Force\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("oH9s-zMEXok", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part-17 ব্যংকিং কোন   Banking Angle with maths", "20:32",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-17\n"
                  "Subject: Physics\n"
                  "Topic: ব্যংকিং কোন   Banking Angle with maths\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("UzJRzPeufrY", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part-18 স্থিতি ঘর্ষন বল, ঘর্ষন কোন, নিশ্চল কোন Friction", "19:26",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-18\n"
                  "Subject: Physics\n"
                  "Topic: স্থিতি ঘর্ষন বল, ঘর্ষন কোন, নিশ্চল কোন Friction\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("7qW6xpeqUrk", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা Theory Part 19 গতীয় ঘর্ষন বল, প্রবাহী ঘর্ষন  Kinetic Friction", "8:52",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Theory Part-19\n"
                  "Subject: Physics\n"
                  "Topic: গতীয় ঘর্ষন বল, প্রবাহী ঘর্ষন  Kinetic Friction\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("8o6JJKn12QE", "Physics1st Chap-4 নিউটনীয় বলবিদ্যা MathPart 1 ব্যংকিং/Banking কোন  এর  Mathmatical Problem", "9:47",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Math Part-1\n"
                  "Subject: Physics\n"
                  "Topic: ব্যংকিং/Banking কোন  এর  Mathmatical Problem\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("sdS5I0cQd8c", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা MathPart 2 ব্যংকিং/Banking কোন এর  Mathmatical Problem", "7:38",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Math Part-2\n"
                  "Subject: Physics\n"
                  "Topic: ব্যংকিং/Banking কোন এর  Mathmatical Problem\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("P5R1O3PvVaI", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা MathPart-3 ভরবেগের সংরক্ষনশীলতার/  Conservation Momentum Maths", "7:19",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Math Part-3\n"
                  "Subject: Physics\n"
                  "Topic: ভরবেগের সংরক্ষনশীলতার/  Conservation Momentum Maths\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ESv5gvCLOyE", "Physics 1st Chap-4 নিউটনীয় বলবিদ্যা MathPart-4 ভরবেগের সংরক্ষনশীলতার/  Conservation Momentum Maths", "5:30",
                  "Video Title: Physics\n"
                  "Lecture: Chap-4 Math Part-4\n"
                  "Subject: Physics\n"
                  "Topic: ভরবেগের সংরক্ষনশীলতার/  Conservation Momentum Maths\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("KvWrXzfDeE4", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-1 পদার্থের অবস্থা | States of Matter", "6:31",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: পদার্থের অবস্থা | States of Matter\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("k602akKfUUQ", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-2 স্থিতিসথাপকতা | Elasticityএর বিভিন্ন Definition", "8:42",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: স্থিতিসথাপকতা | Elasticityএর বিভিন্ন Definition\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Is2VCm7XIbM", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-3 বিকৃতি | Strain", "8:02",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-3\n"
                  "Subject: Physics\n"
                  "Topic: বিকৃতি | Strain\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("8OKen42x-0I", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-4 পীড়ন Stress", "5:32",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: পীড়ন Stress\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("cMmmo5XGlfE", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-5 Hooke's Law with Math Example", "11:43",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-5\n"
                  "Subject: Physics\n"
                  "Topic: Hooke's Law with Math Example\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("8d61fBat3fo", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-6 পীড়ন  বিকৃতি | Stress Strain Graph Explained", "12:44",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-6\n"
                  "Subject: Physics\n"
                  "Topic: পীড়ন  বিকৃতি | Stress Strain Graph Explained\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("DUCRDSC-1n4", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-7 স্থিতিসথাপক গুনাঙ্ক Elastic Constant with math", "10:24",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-7\n"
                  "Subject: Physics\n"
                  "Topic: স্থিতিসথাপক গুনাঙ্ক Elastic Constant with math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("l28QxslRUAU", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-8 স্থিতিসথাপক বিভবশক্তি| Elastic Potential Energy", "9:19",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-8\n"
                  "Subject: Physics\n"
                  "Topic: স্থিতিসথাপক বিভবশক্তি| Elastic Potential Energy\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("eAfBz4ypbyA", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-9 Poison's Ratio", "4:23",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-9\n"
                  "Subject: Physics\n"
                  "Topic: Poison's Ratio\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("A8OugdldOq0", "Physics 1st Chap 7 পদার্থের গাঠনিক ধর্ম TheoryPart-10 কে বেশি স্থিতিসথাপক ইস্পাত নাকি রাবার?", "1:58",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-10\n"
                  "Subject: Physics\n"
                  "Topic: কে বেশি স্থিতিসথাপক ইস্পাত নাকি রাবার?\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("BsdZ8fYNC6M", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-11 সান্দ্রতা | Viscosity", "17:04",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-11\n"
                  "Subject: Physics\n"
                  "Topic: সান্দ্রতা | Viscosity\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("zgDWervjqg8", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-12 ষ্টোকসের সূত্র", "7:39",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-12\n"
                  "Subject: Physics\n"
                  "Topic: ষ্টোকসের সূত্র\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("eTqKDieFpmM", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-13 অন্ত্যবেগ Terminal Velocity", "8:12",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-13\n"
                  "Subject: Physics\n"
                  "Topic: অন্ত্যবেগ Terminal Velocity\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("KMj3QgGNq_k", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-14 পৃষ্ঠটান | Surface Tension", "5:43",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-14\n"
                  "Subject: Physics\n"
                  "Topic: পৃষ্ঠটান | Surface Tension\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Obs4zsifE9s", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-15 আসঞ্জন ও সংশক্তি বল | Cohesive &Adhesive Force", "2:26",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-15\n"
                  "Subject: Physics\n"
                  "Topic: আসঞ্জন ও সংশক্তি বল | Cohesive &Adhesive Force\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ohvhWrVtsUY", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-16 পৃষ্ঠটানের আনবিক তত্ব Molecular Theory", "6:12",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-16\n"
                  "Subject: Physics\n"
                  "Topic: পৃষ্ঠটানের আনবিক তত্ব Molecular Theory\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("5y04yByemcI", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-17 পৃষ্ঠশক্তি | Surface Energy", "8:11",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-17\n"
                  "Subject: Physics\n"
                  "Topic: পৃষ্ঠশক্তি | Surface Energy\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("blljxFbeMAk", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-18 বড় গোলক থেকে ছোট গোলক এর theory + Math", "19:56",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-18\n"
                  "Subject: Physics\n"
                  "Topic: বড় গোলক থেকে ছোট গোলক এর theory + Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("fHSrFE0B-2g", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-19 স্পর্শ কোন Angle of Contact", "10:04",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-19\n"
                  "Subject: Physics\n"
                  "Topic: স্পর্শ কোন Angle of Contact\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("QY2UjuKZOw4", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম TheoryPart-20 স্পর্শ কোন For a Cylinder , Angle of Contact", "20:36",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Theory Part-20\n"
                  "Subject: Physics\n"
                  "Topic: স্পর্শ কোন For a Cylinder , Angle of Contact\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("eRn-xmW7WdE", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম MathPart-2 স্থিতিসথাপক গুনাঙ্কের ও পয়সন অনুপাত  Math", "7:39",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Math Part-2\n"
                  "Subject: Physics\n"
                  "Topic: স্থিতিসথাপক গুনাঙ্কের ও পয়সন অনুপাত  Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("jznaLiNtse0", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম MathPart-3 স্থিতিসথাপক গুনাঙ্কের  Math-2", "17:38",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Math Part-3\n"
                  "Subject: Physics\n"
                  "Topic: স্থিতিসথাপক গুনাঙ্কের  Math-2\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("SgyBOTuvbHc", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম MathPart-4 সান্দ্র বল ও পৃ্ষ্ঠটানের Math", "10:55",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Math Part-4\n"
                  "Subject: Physics\n"
                  "Topic: সান্দ্র বল ও পৃ্ষ্ঠটানের Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("33dAHxBTtgw", "Physics 1st Chap 7 পদার্থের গাঠনিক ধর্ম MathPart-5 সান্দ্রতা ও অন্ত্যবেগের Math", "13:00",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Math Part-5\n"
                  "Subject: Physics\n"
                  "Topic: সান্দ্রতা ও অন্ত্যবেগের Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Y2L9vd33vRs", "Physics 1st Chap-7 পদার্থের গাঠনিক ধর্ম MathPart-6 কৈশিক নল ও তরলের উচ্চতার Math", "13:44",
                  "Video Title: Physics\n"
                  "Lecture: Chap-7 Math Part-6\n"
                  "Subject: Physics\n"
                  "Topic: কৈশিক নল ও তরলের উচ্চতার Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("M6GzbWTV1U4", "Physics 1st Chap-8 পর্যাবৃত্ত গতি TheoryPart-1 Simple harmonic motion", "9:22",
                  "Video Title: Physics\n"
                  "Lecture: Chap-8 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: Simple harmonic motion\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("kMsSSGQotgM", "Physics 1st Chap-8 পর্যাবৃত্ত গতি TheoryPart-2 Simple harmonic motion differential equation", "12:33",
                  "Video Title: Physics\n"
                  "Lecture: Chap-8 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: Simple harmonic motion differential equation\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("rEsGC7YhNmk", "Physics 1st Chap-8 পর্যাবৃত্ত গতি TheoryPart-3 বেগ, সরন and ত্বরন of simple harmonic motion", "25:49",
                  "Video Title: Physics\n"
                  "Lecture: Chap-8 Theory Part-3\n"
                  "Subject: Physics\n"
                  "Topic: বেগ, সরন and ত্বরন of simple harmonic motion\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("yZ-gIqBCifw", "Physics 1st Chap-8 পর্যাবৃত্ত গতি TheoryPart-4 Maximum Minimum velocity(বেগ) and acceleration(ত্বরন)", "12:09",
                  "Video Title: Physics\n"
                  "Lecture: Chap-8 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: Maximum Minimum velocity(বেগ) and acceleration(ত্বরন)\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("onfJOz4SNTw", "Physics 1st Chap-8 পর্যাবৃত্ত গতি TheoryPart-5 সরল ছন্দিত স্পন্দন |simple harmonic motion for spring", "6:48",
                  "Video Title: Physics\n"
                  "Lecture: Chap-8 Theory Part-5\n"
                  "Subject: Physics\n"
                  "Topic: সরল ছন্দিত স্পন্দন |simple harmonic motion for spring\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Vv5Am0DzjwY", "Physics 1st Chap-8পর্যাবৃত্ত গতি TheoryPart-6 frequency and time period for simple harmonic motion", "5:38",
                  "Video Title: Physics\n"
                  "Lecture: Chap-8 Theory Part-6\n"
                  "Subject: Physics\n"
                  "Topic: frequency and time period for simple harmonic motion\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("0tNqLeLfHy8", "Physics 1st Chap-8পর্যাবৃত্ত গতি TheoryPart-7 গতিশক্তি ও বিভবশক্তি for simple harmonic motion", "10:15",
                  "Video Title: Physics\n"
                  "Lecture: Chap-8 Theory Part-7\n"
                  "Subject: Physics\n"
                  "Topic: গতিশক্তি ও বিভবশক্তি for simple harmonic motion\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("HS1tmUKGFiE", "Physics 1st Chap-8 পর্যাবৃত্ত গতি TheoryPart-8 সরল দোলকের পর্যায়কাল | Time period of simple pendulam", "10:54",
                  "Video Title: Physics\n"
                  "Lecture: Chap-8 Theory Part-8\n"
                  "Subject: Physics\n"
                  "Topic: সরল দোলকের পর্যায়কাল | Time period of simple pendulam\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Z2igAYG6Wu8", "Physics 1st Chap-8পর্যাবৃত্ত গতি TheoryPart-9 circular motion of simple harmonic motion", "14:18",
                  "Video Title: Physics\n"
                  "Lecture: Chap-8 Theory Part-9\n"
                  "Subject: Physics\n"
                  "Topic: circular motion of simple harmonic motion\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("V5Fp8JSoRB4", "Physics 1st Chap-8পর্যাবৃত্ত গতি MathPart-1 simple harmonic motion  math part 1", "19:17",
                  "Video Title: Physics\n"
                  "Lecture: Chap-8 Math Part-1\n"
                  "Subject: Physics\n"
                  "Topic: simple harmonic motion  math part 1\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("XxCXR7dq3wM", "Physics 1st Chap-8পর্যাবৃত্ত গতি MathPart-2 simple harmonic motion  math part 2", "12:10",
                  "Video Title: Physics\n"
                  "Lecture: Chap-8 Math Part-2\n"
                  "Subject: Physics\n"
                  "Topic: simple harmonic motion  math part 2\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("0TMQGvfISg4", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas TheoryPart-1 ক্রান্তি তাপমাত্রা, Intro and CriticalTemparature", "7:20",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-1\n"
                  "Subject: Physics\n"
                  "Topic: ক্রান্তি তাপমাত্রা, Intro and CriticalTemparature\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("6uw1fbI9ah0", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas TheoryPart-2  বয়েলের সূত্র ও গ্রাফ Boyl's Law and Graph", "15:01",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-2\n"
                  "Subject: Physics\n"
                  "Topic: বয়েলের সূত্র ও গ্রাফ Boyl's Law and Graph\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("8jOHtGPy1Hs", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas TheoryPart-3  চার্লস এর সূত্র ও গ্রাফ Charles Law and Graph", "15:01",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-3\n"
                  "Subject: Physics\n"
                  "Topic: চার্লস এর সূত্র ও গ্রাফ Charles Law and Graph\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ammP_P9jq34", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas TheoryPart-4  গে লুসাাক এর চাপের সূত্র ও গ্রাফ Law of Pressure", "11:25",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-4\n"
                  "Subject: Physics\n"
                  "Topic: গে লুসাাক এর চাপের সূত্র ও গ্রাফ Law of Pressure\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("VrlOeLhGuDw", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas Theory Part-5 গ্যাসের সমন্বয় সূত্র ও আদর্শ গ্যাস সূত্র", "25:33",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-5\n"
                  "Subject: Physics\n"
                  "Topic: গ্যাসের সমন্বয় সূত্র ও আদর্শ গ্যাস সূত্র\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("g4vfK4IbGys", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas Theory Part-6 গড়বেগ, মূল গড় বর্গবেগ, সর্বাধিক সম্ভব্য বেগ", "8:22",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-6\n"
                  "Subject: Physics\n"
                  "Topic: গড়বেগ, মূল গড় বর্গবেগ, সর্বাধিক সম্ভব্য বেগ\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("l8m-FphG6g4", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas TheoryPart-7 গ্যাসের গতিতত্ব,Kinetic Theory of Gases with Math", "32:27",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-7\n"
                  "Subject: Physics\n"
                  "Topic: গ্যাসের গতিতত্ব,Kinetic Theory of Gases with Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Visoom4kHrQ", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas TheoryPart-8 গড়মুক্ত পথ Mean free Path with Example Math", "11:11",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-8\n"
                  "Subject: Physics\n"
                  "Topic: গড়মুক্ত পথ Mean free Path with Example Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ke_7POt9I-0", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas TheoryPart-9  স্বধীনতার মাত্রাা Degrees of Freedom", "6:33",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-9\n"
                  "Subject: Physics\n"
                  "Topic: স্বধীনতার মাত্রাা Degrees of Freedom\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("qRhvfl3I5ZY", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas TheoryPart-10 আপেক্ষিক আর্দ্রতা Relative Humidity", "12:06",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-10\n"
                  "Subject: Physics\n"
                  "Topic: আপেক্ষিক আর্দ্রতা Relative Humidity\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ZhU85y5qprY", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas TheoryPart-11 শিশিরাঙ্ক ও আপেক্ষিক আর্দ্রতা, Dew Point", "3:56",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-11\n"
                  "Subject: Physics\n"
                  "Topic: শিশিরাঙ্ক ও আপেক্ষিক আর্দ্রতা, Dew Point\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("ut4-oYlDYn0", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas TheoryPart-12 বাষ্পচাপ, সম্পৃক্ত বাষ্পচাপ, অসম্পৃক্ত বাষ্পচাপ", "9:40",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Theory Part-12\n"
                  "Subject: Physics\n"
                  "Topic: বাষ্পচাপ, সম্পৃক্ত বাষ্পচাপ, অসম্পৃক্ত বাষ্পচাপ\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("Y8jJVd_lsQY", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas MathPart-1 সমুদ্রের/হ্রদের গভীরতা, Deepness of Sea", "10:21",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Math Part-1\n"
                  "Subject: Physics\n"
                  "Topic: সমুদ্রের/হ্রদের গভীরতা, Deepness of Sea\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("asOgyc79yEk", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas MathPart-2 সমুদ্রের/হ্রদের গভীরতা, Deepness of Sea", "12:51",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Math Part-2\n"
                  "Subject: Physics\n"
                  "Topic: সমুদ্রের/হ্রদের গভীরতা, Deepness of Sea\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("hHk6aan_Q5g", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas MathPart-3 আপেক্ষিক আর্দ্রতা | Relative Humidity Related Math", "18:05",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Math Part-3\n"
                  "Subject: Physics\n"
                  "Topic: আপেক্ষিক আর্দ্রতা | Relative Humidity Related Math\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
    FT_SEED_VIDEO("35fNiWyTQnY", "Physics Chap-10 আদর্শ গ্যাস Ideal Gas MathPart-5 আপেক্ষিক আর্দ্রতা ও শিশিরাঙক Relative Humidity,Dew", "19:50",
                  "Video Title: Physics\n"
                  "Lecture: Chap-10 Math Part-5\n"
                  "Subject: Physics\n"
                  "Topic: আপেক্ষিক আর্দ্রতা ও শিশিরাঙক Relative Humidity,Dew\n"
                  "Class: HSC Physics\n"
                  "Lectured by: One Hour Classroom"),
};

static const char *const playlist_00_videos[] = {
    "swG5gw9LRTg", "Rr245VqcQ4w", "EztmdoZlUo8", "MMijlM_H8QY", "sC452G4iMMs", "Klcv-lNpNwg",
    "5vTskSdl2d4", "NFtSYeXEHyg", "MNZrUJZxsv0", "Bd0KOmxyWZ4", "6p2iHITZeu0", "I16WBSPhJMI",
    "qvR_MzYTfvg", "DA-V_CjPwzQ", "OepmNomqxs0", "a7soO4Jf4Yg", "fp4OOCjk-e4", "QPC_jlYw-34",
    "MYy6w4dvqoM", "8Djuagzvz18", "A4n8pNoCQuE", "WKiPG9fjIIs", "5WSLfplktU0", "Di-fHNrW69Y",
    "DzAkOUu5cAk", "JmtPPBULB7U", "72tUMfnLG_k", "iBEagDBI7Cw", "7L7wi-8CBBE", "HfOQL-QnTtk",
    "nZ5i5x0QZNo", "WCAiMzOVahg", "ysP7UN8TNsM", "ht3OqNBndNk", "CCw8XZNnrrc", "6eWsxFIGJCg",
    "xP7QnNMc0mk", "hdwrcosfoT0", "ec6Muyl7i9M", "XWS0LOr4Za8", "IXtgU0VTbuU", "4s2D8mCeKf4",
    "JLzdm47-SuQ", "X3mm0d1jm3c", "XYAFEeOJAz4", "PJ_XzIIya1E", "WuEG1qtmACk", "ND5chjMjP2c",
    "hRnMdfoFPvQ", "0O4a-FhfyCY", "UaNXW_RjhiM", "hrT5PA6T_B4", "zc24I-XHMTY", "XaHE-ZRLyp4",
    "tX4S37bq6HA", "vWWqJjL5l2g", "ZTSAd0pZVvk", "wUqx8T67oIA", "QvRiYTkM1wo", "moKifQ36x4c",
    "64OkHGiq9Fw", "vGmD926gdjE", "exIZMYGGJS0", "xPci6O6KQUI", "YyN7kgvtnpI", "H4uM4ll2ZQQ",
    "FA_eIOWrQUk", "uMdFiAKong0", "pTYH2w7VvDY", "Ahv5sM44Yc0", "iNQri1sbafU", "pR8rgdS-QNQ",
    "Me-WClTX3gs", "Yp5YaJCmmqc", "2EwElIyvyys", "W5HlbKZv5ig", "xIx718RNFSo", "DrLOoPVSxyI",
    "v8WXH7a6GZM", "1Wzeedr4upM", "2_8-pz-IfG4", "wz5w-pPsmj8", "Sa65WuwmBrg", "9_k4Nw5120E",
    "2qq8E8OACBU", "ODKOMNmz_k8", "uVh7vBquEh4", "PqXEAjb173s", "aZHiPG037J4", "1ezoJ17gWN8",
    "OTqhkJHKb9o", "D4KV-ZWtUHI", "tyRQiNRXXlI", "vIK1KcJoGzQ", "T556frL8COk", "jjeC1IRKnmk",
    "OZeXFYDaQec", "IQ93GBVbzSU",
};

static const char *const playlist_01_videos[] = {
    "3YdhP96JH2I", "G2YgziY-S8k", "rk9mdi0AM4o", "h2fZjSpnRFc", "PiEMxud--Hg", "sjYcUQa4kJw",
    "Di9emi3gsoo", "Tm7ib5GihmE", "ceoN4qLu3GA", "gHi7Zo-lfT0", "ZrvgcbQeOw8", "rRNuqcy4sb4",
    "vqwAEU-naeQ", "uXeWHZQzVaw", "UQ-iHTvRl08", "922yOa_3B3I", "jJb8yJJ2T2Y", "dsE4IltiCCU",
    "vHHpBrl0y0k", "hPcL8MMZYWY", "Im4WQdEgpNU", "IHIlE99x78I", "DzhGwWBpFYU", "63H4QW24AaE",
    "1rBz8lySwe4", "i_p4R9UNd_8", "Q7d7NzDsmdw", "Ty8ZdZXNOQU", "84FGkqbG1xA", "QgxbwCuN1OI",
    "gh6kOvQQbrU", "zCHKsvgQPok", "yQ8ByTDXEhE", "MZDJ2bCr3wo", "7S6W_54BwAs", "OLf1vXqPPko",
    "_w9ENnWWHrs", "el9wDyTI028", "cSwrp9PcneQ", "ALuR_vjbLPY", "oH9s-zMEXok", "UzJRzPeufrY",
    "7qW6xpeqUrk", "8o6JJKn12QE", "sdS5I0cQd8c", "P5R1O3PvVaI", "ESv5gvCLOyE", "KvWrXzfDeE4",
    "k602akKfUUQ", "Is2VCm7XIbM", "8OKen42x-0I", "cMmmo5XGlfE", "8d61fBat3fo", "DUCRDSC-1n4",
    "l28QxslRUAU", "eAfBz4ypbyA", "A8OugdldOq0", "BsdZ8fYNC6M", "zgDWervjqg8", "eTqKDieFpmM",
    "KMj3QgGNq_k", "Obs4zsifE9s", "ohvhWrVtsUY", "5y04yByemcI", "blljxFbeMAk", "fHSrFE0B-2g",
    "QY2UjuKZOw4", "eRn-xmW7WdE", "jznaLiNtse0", "SgyBOTuvbHc", "33dAHxBTtgw", "Y2L9vd33vRs",
    "M6GzbWTV1U4", "kMsSSGQotgM", "rEsGC7YhNmk", "yZ-gIqBCifw", "onfJOz4SNTw", "Vv5Am0DzjwY",
    "0tNqLeLfHy8", "HS1tmUKGFiE", "Z2igAYG6Wu8", "V5Fp8JSoRB4", "XxCXR7dq3wM", "0TMQGvfISg4",
    "6uw1fbI9ah0", "8jOHtGPy1Hs", "ammP_P9jq34", "VrlOeLhGuDw", "g4vfK4IbGys", "l8m-FphG6g4",
    "Visoom4kHrQ", "ke_7POt9I-0", "qRhvfl3I5ZY", "ZhU85y5qprY", "ut4-oYlDYn0", "Y8jJVd_lsQY",
    "asOgyc79yEk", "hHk6aan_Q5g", "35fNiWyTQnY",
};

static const FtPlaylistSeed playlists[] = {
    FT_SEED_PLAYLIST("Physics_2nd_Paper_Class_11_12", "Physics 2nd Paper Class 11/12", playlist_00_videos),
    FT_SEED_PLAYLIST("Physics_1st_Paper_Class_11_12", "Physics 1st Paper Class 11/12", playlist_01_videos),
};

const FtChannelSeed ft_channel_seed_one_hour_classroom = {
    .id = "UCRmXGgiNjFfBs-t8LvF74Bw",
    .url = "https://www.youtube.com/@onehourclassroom1723",
    .name = "One Hour Classroom",
    .handle = "@onehourclassroom1723",
    .avatar_color = "bg-amber-600",
    .initials = "OHC",
    .subscriber_count = "12.8K",
    .description =
        "",

    /* Defaults for the video cards in this channel. */
    .video_channel_name = "One Hour Classroom",
    .video_avatar_color = "bg-red-600",
    .video_initials = "??",

    .videos = videos,
    .video_count = G_N_ELEMENTS(videos),
    .playlists = playlists,
    .playlist_count = G_N_ELEMENTS(playlists),
};
