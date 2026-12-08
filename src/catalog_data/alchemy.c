/*
 * আলকেমি (Alchemy) — built-in catalog seed.
 *
 * Edit the videos and playlists below to add or change content.
 * Thumbnails are derived from the video ids and channel metadata is
 * inherited from the ft_channel_seed_alchemy record at the bottom of
 * this file. See src/catalog_data/README.md for the data format.
 */

#include "catalog_data.h"

static const FtVideoSeed videos[] = {
    FT_SEED_VIDEO("Zz_fOmRFN88", "গুণগত রসায়ন (Qualitative Chemistry)। All in One", "11:26:49",
                  "শাওন রেজা\n"
                  "নটরডেম কলেজ\n"
                  "জেনেটিক ইঞ্জিনিয়ারিং, ঢাবি।\n"
                  "class note: https://drive.google.com/file/d/16wY0SoSXwaKSVtGFUIbJW5G56KaR0O3A/view"),
    FT_SEED_VIDEO("H83W_HTlzlc", "রাসায়নিক পরিবর্তন (Chemical Change)। All in One", "7:25:49",
                  "শাওন রেজা\n"
                  "নটরডেম কলেজ\n"
                  "জেনেটিক ইঞ্জিনিয়ারিং, ঢাবি।\n"
                  "class note: https://drive.google.com/drive/folders/16V382ng4SguwD9JqwAxmxGBTIEDcl4Jy"),
    FT_SEED_VIDEO("zLC6TKypyjU", "পরিমাণগত রসায়ন (Quantitative Chemistry)। All in One", "8:03:16",
                  "শাওন রেজা\n"
                  "নটরডেম কলেজ\n"
                  "জেনেটিক ইঞ্জিনিয়ারিং, ঢাবি।\n"
                  "class note: https://drive.google.com/drive/folders/1MYuC1EMSIGTWpa74nSDaDh4lXttNSg9I"),
    FT_SEED_VIDEO("lJoeZDLsU64", "তড়িৎ রসায়ন (Electro Chemistry)। All in One", "8:19:38",
                  "শাওন রেজা\n"
                  "নটরডেম কলেজ\n"
                  "জেনেটিক ইঞ্জিনিয়ারিং, ঢাবি।\n"
                  "class note: https://drive.google.com/drive/folders/1ujmqkJaBXMsNReYcWWDSBjLzbR8PS9WW"),
    FT_SEED_VIDEO("kokKBsLZOk8", "HSC 27: গুণগত রসায়ন। Mission Year Final. Qualitative Chemistry", "4:34:19",
                  "Class note 01: https://drive.google.com/file/d/1_EMrnoa46wFEpFE6wbWfDbsnXrkisQ4c/view?usp=sharing\n"
                  "Class note 02:\n"
                  "https://drive.google.com/file/d/1kYVa6g8dsuf-PcvzH_ZyzH6cQpMsA3TB/view\n"
                  "Genetic Engineering, DU.\n"
                  "fb group:\n"
                  "  / 521646403299817  \n"
                  "fb page\n"
                  "  / shaownreza12"),
    FT_SEED_VIDEO("CCkzzRQuTao", "HSC 27: মৌলের পর্যায়বৃত্ত ধর্ম ও রাসায়নিক বন্ধন । Mission Year Final: Periodic Properties and Bonds", "4:02:47",
                  "Class note 01: https://drive.google.com/file/d/11-d3bGsKYPLwc-H_fstb-e8s2lUDVRwg/view\n"
                  "Class note 02: https://drive.google.com/file/d/11-d3bGsKYPLwc-H_fstb-e8s2lUDVRwg/view\n"
                  "Genetic Engineering, DU.\n"
                  "fb group:\n"
                  "  / 521646403299817  \n"
                  "fb page\n"
                  "  / shaownreza12"),
    FT_SEED_VIDEO("jRT3nJSi2XA", "কর্মমূখী রসায়ন (Vocational Chemistry)। All in One", "1:37:01",
                  "শাওন রেজা\n"
                  "নটরডেম কলেজ\n"
                  "জেনেটিক ইঞ্জিনিয়ারিং, ঢাবি।\n"
                  "class notes: https://drive.google.com/file/d/1ppu2-vVejXpF1QNzFHR4OamuHwe1iiPq/view"),
    FT_SEED_VIDEO("I9qN6pCzqeU", "HSC Foundation: একক রূপান্তর (Unit Conversion)", "33:56",
                  "শাওন রেজা\n"
                  "নটরডেম কলেজ\n"
                  "জেনেটিক ইঞ্জিনিয়ারিং, ঢাবি।"),
    FT_SEED_VIDEO("RQycfd6ADlQ", "HSC Foundation: SI, CGS, FPS, MKS System (একক পদ্ধতি)", "15:53",
                  "শাওন রেজা\n"
                  "নটরডেম কলেজ\n"
                  "জেনেটিক ইঞ্জিনিয়ারিং, ঢাবি।"),
    FT_SEED_VIDEO("fVYWwJNtxrY", "HSC Foundation: Application of Units in Equation (সমীকরণে একক বসানোর নিয়ম)", "10:49",
                  "শাওন রেজা\n"
                  "নটরডেম কলেজ\n"
                  "জেনেটিক ইঞ্জিনিয়ারিং, ঢাবি।"),
    FT_SEED_VIDEO("iwA47iju5n8", "HSC Foundation: Molar Mass vs Atomic Mass vs Molecular Mass(মোলার ভর vs পারমাণবিক ভর vs আণবিক ভর)", "13:45",
                  "শাওন রেজা\n"
                  "নটরডেম কলেজ\n"
                  "জেনেটিক ইঞ্জিনিয়ারিং, ঢাবি।"),
    FT_SEED_VIDEO("7AlCvxOKoSE", "HSC Foundation: Molar Volume (মোলার আয়তন)", "9:38",
                  "শাওন রেজা\n"
                  "নটরডেম কলেজ\n"
                  "জেনেটিক ইঞ্জিনিয়ারিং, ঢাবি।"),
    FT_SEED_VIDEO("kRnXF7BP-_8", "Organic Conversion (Aliphatic)। অর্গানিক কনভার্সন (অ্যালিফ্যাটিক)", "41:41",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: Organic Conversion (Aliphatic)। অর্গানিক কনভার্সন (অ্যালিফ্যাটিক)\n"
                  "Subject: Chemistry\n"
                  "Topic: Organic Conversion (Aliphatic)\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("RAKLOaEjfrY", "Organic Conversion (Aromatic)। অর্গানিক কনভার্সন (অ্যারোমেটিক)", "1:02:58",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: Organic Conversion (Aromatic)। অর্গানিক কনভার্সন (অ্যারোমেটিক)\n"
                  "Subject: Chemistry\n"
                  "Topic: Organic Conversion (Aromatic)\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("5UZ60arP1qo", "01. Introduction to Organic Chemistry (জৈব রসায়নের সূচনা ও ইতিহাস) । জৈব রসায়ন | Basic to Admission", "1:23:38",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 01. Introduction to Organic Chemistry (জৈব রসায়নের সূচনা ও ইতিহাস) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Introduction to Organic Chemistry\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("ULkubqXJoFE", "02. Homologous Series (সমগোত্রীয় শ্রেণি) । জৈব রসায়ন | Basic to Admission", "1:40:34",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 02. Homologous Series (সমগোত্রীয় শ্রেণি) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Homologous Series\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("cS2kG4S7r2M", "03. Nomenclature 01 (জৈব যৌগের নামকরণ-01) । জৈব রসায়ন | Basic to Admission", "1:56:22",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 03. Nomenclature 01 (জৈব যৌগের নামকরণ-01) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Nomenclature 01\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("mLz9SuJ2RqY", "04. Nomenclature 02 (জৈব যৌগের নামকরণ-02) । জৈব রসায়ন | Basic to Admission", "1:54:45",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 04. Nomenclature 02 (জৈব যৌগের নামকরণ-02) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Nomenclature 02\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("eVr120ziUqI", "05. Nomenclature 03 (জৈব যৌগের নামকরণ-03) । জৈব রসায়ন | Basic to Admission", "1:40:46",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 05. Nomenclature 03 (জৈব যৌগের নামকরণ-03) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Nomenclature 03\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("3spJK2nVFfY", "06. Nomenclature 04 (জৈব যৌগের নামকরণ-04) । জৈব রসায়ন | Basic to Admission", "37:53",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 06. Nomenclature 04 (জৈব যৌগের নামকরণ-04) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Nomenclature 04\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("U-MkrhLudqU", "07. Isomerism 01 (সমাণুতা-01) । জৈব রসায়ন | Basic to Admission", "50:32",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 07. Isomerism 01 (সমাণুতা-01) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Isomerism 01\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("99_W0Jvr7eI", "08. Isomerism 02 (সমাণুতা-02) । জৈব রসায়ন | Basic to Admission", "59:24",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 08. Isomerism 02 (সমাণুতা-02) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Isomerism 02\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("cWSM2u3FWHA", "09. Isomerism 03 (জ্যামিতিক সমাণুতা) । জৈব রসায়ন | Basic to Admission", "1:28:32",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 09. Isomerism 03 (জ্যামিতিক সমাণুতা) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Isomerism 03\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("Gne3WZkeoPo", "10. Isomerism 04 (আলোক সমাণুতা) । জৈব রসায়ন | Basic to Admission", "1:53:02",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 10. Isomerism 04 (আলোক সমাণুতা) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Isomerism 04\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("x-PK5b1-eNc", "11. Organic Chemistry (প্র্যাক্টিস ক্লাস) । জৈব রসায়ন | Basic to Admission", "1:06:36",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 11. Organic Chemistry (প্র্যাক্টিস ক্লাস) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Organic Chemistry Practice\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("OiCEr7JO1VU", "12. Organic Chemistry ABC (কিছু প্রাথমিক ধারণা) । জৈব রসায়ন | Basic to Admission", "1:23:18",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 12. Organic Chemistry ABC (কিছু প্রাথমিক ধারণা) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Organic Chemistry ABC Part 01\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("aV9VCHUi4Xg", "13. Organic Chemistry ABC (কিছু প্রাথমিক ধারণা) - Part - 02। জৈব রসায়ন | Basic to Admission", "1:49:51",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 13. Organic Chemistry ABC (কিছু প্রাথমিক ধারণা) - Part - 02। জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Organic Chemistry ABC Part 02\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("uX3W-xs15fk", "14. Aromatic Hydrocarbon (হাকেল তত্ত্ব) । জৈব রসায়ন | Basic to Admission", "1:00:18",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 14. Aromatic Hydrocarbon (হাকেল তত্ত্ব) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Aromatic Hydrocarbon\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("MEf78sXAMPI", "15. Benzene-01 (বেনজিন-01) । জৈব রসায়ন | Basic to Admission", "1:16:45",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 15. Benzene-01 (বেনজিন-01) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Benzene 01\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("hn9telypmRA", "16. Benzene-02 (বেনজিন-02) । জৈব রসায়ন | Basic to Admission", "1:56:41",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 16. Benzene-02 (বেনজিন-02) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Benzene 02\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("kafwtZwRsjY", "17. Toluene (টলুইন) । জৈব রসায়ন | Basic to Admission", "1:46:55",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 17. Toluene (টলুইন) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Toluene\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("A2KKAcJA0yg", "18. Alkene (অ্যালকিন) । জৈব রসায়ন | Basic to Admission", "1:56:07",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 18. Alkene (অ্যালকিন) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Alkene\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("qORiNZRDdKA", "19. Alkyne (অ্যালকাইন) । জৈব রসায়ন | Basic to Admission", "1:19:22",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 19. Alkyne (অ্যালকাইন) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Alkyne\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("NnfLXUGmbuI", "20. Alkyl Halide (অ্যালকাইল হ্যালাইড) । জৈব রসায়ন | Basic to Admission", "1:23:16",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 20. Alkyl Halide (অ্যালকাইল হ্যালাইড) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Alkyl Halide 01\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("h7r5AdQfk4g", "21. Alkyl Halide-02 (অ্যালকাইল হ্যালাইড-02) । জৈব রসায়ন | Basic to Admission", "1:27:36",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 21. Alkyl Halide-02 (অ্যালকাইল হ্যালাইড-02) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Alkyl Halide 02\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("jM9xBJrYNaA", "22. Alcohol (অ্যালকোহল) । জৈব রসায়ন | Basic to Admission", "1:32:42",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 22. Alcohol (অ্যালকোহল) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Alcohol\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("VElosPpBFbM", "23. Phenol (ফেনল) । জৈব রসায়ন | Basic to Admission", "1:15:38",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 23. Phenol (ফেনল) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Phenol\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("VitdAG_o7g8", "24. Carbonyl Carbon-01 (কার্বনিল কার্বন-০১) । জৈব রসায়ন | Basic to Admission", "2:08:20",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 24. Carbonyl Carbon-01 (কার্বনিল কার্বন-০১) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Carbonyl Carbon 01\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("nDYFaXxcVlM", "25. Carbonyl Carbon-00 (কার্বনিল কার্বন-০২) । জৈব রসায়ন | Basic to Admission", "33:16",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 25. Carbonyl Carbon-00 (কার্বনিল কার্বন-০২) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Carbonyl Carbon 02\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("sSkIv3Z-mN8", "26. Acid (জৈব এসিড) । জৈব রসায়ন | Basic to Admission", "1:39:29",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 26. Acid (জৈব এসিড) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Organic Acid\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
    FT_SEED_VIDEO("saHo-VAc_GE", "27. Amine and biomolecule (অ্যামিন ও জৈব অণু) । জৈব রসায়ন | Basic to Admission", "1:47:57",
                  "Video Title: Organic Chemistry\n"
                  "Lecture: 27. Amine and biomolecule (অ্যামিন ও জৈব অণু) । জৈব রসায়ন | Basic to Admission\n"
                  "Subject: Chemistry\n"
                  "Topic: Amine and Biomolecule\n"
                  "Class: HSC & Admission\n"
                  "Lectured by: আলকেমি (Alchemy)"),
};

static const char *const playlist_00_videos[] = {
    "Zz_fOmRFN88", "H83W_HTlzlc", "zLC6TKypyjU", "lJoeZDLsU64", "jRT3nJSi2XA", "kokKBsLZOk8",
    "CCkzzRQuTao",
};

static const char *const playlist_01_videos[] = {
    "I9qN6pCzqeU", "RQycfd6ADlQ", "fVYWwJNtxrY", "iwA47iju5n8", "7AlCvxOKoSE",
};

static const char *const playlist_02_videos[] = {
    "kRnXF7BP-_8", "RAKLOaEjfrY", "5UZ60arP1qo", "ULkubqXJoFE", "cS2kG4S7r2M", "mLz9SuJ2RqY",
    "eVr120ziUqI", "3spJK2nVFfY", "U-MkrhLudqU", "99_W0Jvr7eI", "cWSM2u3FWHA", "Gne3WZkeoPo",
    "x-PK5b1-eNc", "OiCEr7JO1VU", "aV9VCHUi4Xg", "uX3W-xs15fk", "MEf78sXAMPI", "hn9telypmRA",
    "kafwtZwRsjY", "A2KKAcJA0yg", "qORiNZRDdKA", "NnfLXUGmbuI", "h7r5AdQfk4g", "jM9xBJrYNaA",
    "VElosPpBFbM", "VitdAG_o7g8", "nDYFaXxcVlM", "sSkIv3Z-mN8", "saHo-VAc_GE",
};

static const FtPlaylistSeed playlists[] = {
    FT_SEED_PLAYLIST("Chemistry_All_In_One_01", "All in One", playlist_00_videos),
    FT_SEED_PLAYLIST("HSC_Foundation_02", "HSC Foundation", playlist_01_videos),
    FT_SEED_PLAYLIST("Chemistry_Organic_Chemistry_01", "Organic Chemistry (জৈব রসায়ন)", playlist_02_videos),
};

const FtChannelSeed ft_channel_seed_alchemy = {
    .id = "UC8SDY8Wr6s6DIofumkZGfxg",
    .url = "https://www.youtube.com/channel/UC8SDY8Wr6s6DIofumkZGfxg",
    .name = "আলকেমি (Alchemy)",
    .handle = "@alchemy149",
    .avatar_color = "bg-emerald-600",
    .initials = "AL",
    .subscriber_count = "340K",
    .description =
        "Science, Philosophy & Thought-provoking Bengali video essays and documentaries.",

    /* Defaults for the video cards in this channel. */
    .video_channel_name = "আলকেমি (Alchemy)",
    .video_avatar_color = "bg-red-600",
    .video_initials = "??",

    .videos = videos,
    .video_count = G_N_ELEMENTS(videos),
    .playlists = playlists,
    .playlist_count = G_N_ELEMENTS(playlists),
};
