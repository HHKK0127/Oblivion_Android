#!/usr/bin/env python3
"""Generate docs/data/books.tsv (35-book validation set, #271)."""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import f_data_common as common  # noqa: E402

SCROLL_FLAGS = ROOT / "docs/evidence/271/06_scroll_flags.md"
PAGES_LOG = ROOT / "docs/evidence/pilot_1a/31_pages_racefixed_log.txt"
HEADERS = ["formid", "editor_id", "flags", "class", "pages", "has_hr",
           "img_count", "is_scroll", "font", "first_line", "evidence"]
HAS_HR = {"000c7b33", "0008209a", "00003aa3", "000228f1"}
FONT = "Kingthings_Regular"
EVIDENCE = ("docs/evidence/271/06_scroll_flags.md; docs/evidence/271/03_35_books.txt; "
            "docs/evidence/271/08_scroll_layout.md; "
            "docs/evidence/pilot_1a/31_pages_racefixed_log.txt; "
            "tmp/re/v917_hr_coverage.md; tmp/re/v900_longrun_book_pilot.md; "
            "Oblivion.esm:BOOK")
ESM_FIELDS = {
    '000c7b33': {'editor_id': 'MS45Bible', 'first_line': 'Given to me by the Chief of the Deep Ones. He taught me his language and his runes. This is the ancient lore of his people which we shall follow from now until forever.'},
    '0008dc4a': {'editor_id': 'DAVaerminaArkvedNote02', 'first_line': '[blank crumpled piece of paper with a line written in a trembling hand]'},
    '0006b5c0': {'editor_id': 'ClutterLoveLetter01', 'first_line': "I can't wait to see you tonight. My every day is spent thinking about when we will next be together. Soon we will be married and we can be together forever."},
    '0006b5d3': {'editor_id': 'ClutterBravilShop06', 'first_line': "The Archer's Paradox has everything a hunter might need. If it's sharp and pointy, the odds are we have it, and at a better price than anywhere else."},
    '00071d50': {'editor_id': 'DarkClaudiusHouseNote', 'first_line': 'For public notice:This property has been seized by the Imperial Legion, and its owner imprisoned.Rituals to the Night Mother, or any other attempt to contact the Dark Brotherhood, will not be tolerated!-- Adamus Phillida, Imperial Legion Commander'},
    '0008dccb': {'editor_id': 'SEBookSixteenAccordsofMadnessV6', 'first_line': 'Sixteen Accords of Madness'},
    '000b162f': {'editor_id': 'HouseSkingradWallHangL2Receipt', 'first_line': 'This entitles the bearer to various wall hangings that will be promptly delivered to your home in Skingrad. This includes:6 Tapestries5 PaintingsWe use only the finest wood and craftsmanship in all our products.Please, come back soon!GunderColovian Traders'},
    '00185934': {'editor_id': 'MS47AncotarsJournal', 'first_line': '12th of Rains Hand: Today I begin my great project on the spontaneous generation of life. I expect that there will be difficult days ahead, but if I succeed, my place among the great mages of history will be assured.'},
    '0008209a': {'editor_id': 'XPDireWarrenJournal02', 'first_line': 'Second Seed, Tirdas'},
    '0000c22a': {'editor_id': 'TG07SealedForgedList', 'first_line': 'Hieronymus Lex, eminently qualified - my personal recommendation'},
    '00022db0': {'editor_id': 'TG11ElderScroll', 'first_line': ''},
    '00028d79': {'editor_id': 'MS38ListBernadetteTotius', 'first_line': 'These people MUST be killed! There is no choice, they are definitely conspiring against me.'},
    '00028d7c': {'editor_id': 'MS38ListDavideTotius', 'first_line': 'These people MUST be killed! There is no choice, they are definitely conspiring against me.'},
    '00028d7f': {'editor_id': 'MS38ListBernadette', 'first_line': 'Bernadette Peneles MUST be killed! There is no choice, she is definitely conspiring against me.'},
    '00028d80': {'editor_id': 'MS38ListDavide', 'first_line': 'Davide Surilie MUST be killed! There is no choice, he is definitely conspiring against me.'},
    '00028d82': {'editor_id': 'MS38ListTotius', 'first_line': 'Toutius Sextius MUST be killed! There is no choice, he is definitely conspiring against me.'},
    '00094085': {'editor_id': 'MS05PatienceScroll', 'first_line': ''},
    '000aa082': {'editor_id': 'MQ02CrumpledPinerLetter02', 'first_line': 'Mother,'},
    '000c7631': {'editor_id': 'MG11SoulGemNote', 'first_line': 'To the Anchorites:'},
    '000cd31e': {'editor_id': 'TESTElderScroll', 'first_line': ''},
    '000aa07e': {'editor_id': 'CrumpledPaperReadableBlank01', 'first_line': '[blank crumpled piece of paper]'},
    '00003aa3': {'editor_id': 'MS02TomeofUnlife', 'first_line': ''},
    '000228f1': {'editor_id': 'DAOghmaInfinium', 'first_line': ''},
    '0003d06b': {'editor_id': 'MS26AudensNote', 'first_line': "I used to be somebody. I was a captain of the guard in the Imperial City until that fleabitten hero decided to poke his nose in my business. I have a plan to get out of the Imperial prison. Apparently there is a secret escape tunnel used by the royal family. When I get out I'm going to settle the score with that hero. Then I'll take care of those two snitches Ruslan and Luronk. The sweetest of all will be Itius Hayn. I'll make him squeal first."},
    '00024596': {'editor_id': 'Book4RareCharterDarkBrotherhood', 'first_line': 'The Five Tenets'},
    '000c4a2b': {'editor_id': 'TG11LostHistoriesOfTamriel', 'first_line': "In an earlier volume I discussed the vagaries and influences of the Aedric prophesies, more commonly known as the Elder Scrolls. Readers wanting to know the history behind the highly inappropriate appellation 'Aedric' can refer to chapters 23 through 27 of my previous work for a full explanation as well as the incompetencies of my good comrade Therin of Mournhold, who named them thus."},
    '00072296': {'editor_id': 'DarkJournalClaudius', 'first_line': "Entry 1: I've made up my mind. I don't care what it takes, I'll have my revenge! I've heard the stories about the Dark Brotherhood, about how they'll come to you if you perform some kind of ritual to their Night Mother. I don't know who or what the Night Mother is, and I don't give a damn! If I can do it, I will. I'll give the Dark Brotherhood anything they want, so long as they do what I can't...Entry 2: I've learned how to perform the ritual and have procured the necessary items. The bones and skull were easy enough to get, but the heart and skill were a bit more difficult. I'll make the preparations in the cellar.Entry 3: It worked! Last night I was visited by someone, a representative from the Dark Brotherhood! The Night Mother heard my prayers! The money was exchanged, and the man promised me I would have satisfaction. I don't know where he's hiding, and neither does the Dark Brotherhood, but as soon as he's located, Rufio will die!"},
    '00022b05': {'editor_id': 'MQ05CommentariesV2', 'first_line': 'COMMENTARIES ON THE MYSTERIUM XARXES'},
    '0002a577': {'editor_id': 'FGD01BrenusAstisJournal', 'first_line': 'Various Studies on the Fauna of CyrodiilBrenus Astis, Scholar[much of this journal has become unreadable]...the Cyrodiilic Rat appears less aggressive than its counterpart in various other provinces. They are prevalent in all parts of Cyrodiil, equally at home in basement dwellings, caves, ruins, or grasslands. They are known to carry disease, and their bites can be painful....[Illegible]...though once thought to be intelligent. They are social creatures, often appearing in groups numbering twenty or more. The largest male dominates this clan structure, and seems to have breeding rights with all females of reproductive age. Younger males will often challenge the older, dominant males in a fight to the death. Their horns locked, the two minotaurs will wrestle until one can no longer continue. This often....[Missing]...called "Billies" by many of the local farmers. But, is this so-called "land dreugh" actually of any relation to the sea-dwelling dreugh? There certainly seem to be similarities in morphology, especially in the region of the head and thorax. And they produce the same "dreugh wax" found in the aquatic creatures. However, while true dreugh are known to be cunning, even intelligent, these "land dreugh" demonstrate none of the same intelligence. They are violent and aggressive, killing indiscriminately. Some believe them to be of Daedric origins, perhaps related to the Spider Daedra. That, however, is not the opinion of this researcher. It appears more likely that the "land dreugh" are a distant relative of the true dreugh, perhaps an ancestor from far back on the evolutionary timeline....[Missing]Much has been made of the fact that trolls can be killed only by application of fire, whether it be by spell or torch. This is, in fact, a myth. Trolls do seem to have a weakness to fire and fire-based spells, and a fantastic ability to regenerate tissue, but they can be killed by conventional means. One should note, however, that trolls should absolutely not....[The rest of this journal is unreadable.]'},
    '00038b2f': {'editor_id': 'MS52LordJournal', 'first_line': "Entry 1. Beauty! Pure and sublime. That is the only way to accurately describe my love, the maiden gro-Malog. True, the Orcs of Tamriel are often vilified by the other citizens of the Empire, and rarely would they be considered a pleasure to look upon. So, is my maiden Luktuv a rare breed of Orc, unlike the rest of her kin in physical appearance? Nay. In fact, she is the perfect representative of her race, green skin, muscular frame and all. But beautiful she is, all the same. For who am I to judge? Who am I to criticize when so many would condemn my very existence? I can only hope my love is as understanding when she learns of my unique condition, for I have yet to reveal that most precious of secrets. Entry 2: Damn the politics of my station! Taxation and trade negotiations and meetings with disingenuous aristocrats -- it's sometimes enough to make me regret my birthright altogether. I've spent the latter half of my life hiding my identity, guarding my secret. But now I am faced with an even greater challenge, for if word were to get out that I have fallen in love with a servant -- and an Orc, no less -- I would be all but ruined! Such is the life of the Cyrodilic nobleman. Entry 3: Curse me for a coward, but I have not yet found the strength to tell my beloved Luktuv the truth. Perhaps it's for the best, for what benefit is there in her knowing? She would share all of my fears but none of my abilities. Her life would become one of doubt and uncertainty. Still, if she is to spend her remaining mortal days with me, she has the right to know the truth. Entry 4: Joy and exaltation! She is with child! My beloved Luktuv is carrying my child! The midwives predict a boy, and we have already settled on the name Agronak. In truth, I never realized such miracles were even possible, but the Divines have granted us their blessing, and so shall it be. I must wonder, of course, if my dear child will share in my Dark Gift. Only time will tell. Entry 5: Tonight the truth will be revealed. I will tell my beloved Luktuv everything. She will know who and what I am, and we will decide how best to raise the precious child that grows in her womb. Entry 6: Betrayal! Foul and loathsome harlot! How dare Luktuv question my motives, question the love I have for my own unborn child! When she learned the truth, that I, the Lord Lovidicus, am no longer human, that I have walked Tamriel as a vampire for the past two hundred years, how quickly she judged me! So, I am a monster, am I? Perhaps I should have proven her right. Perhaps I should have drained her dry when I had the chance! But I loved her, as deeply as a man has ever loved a woman, and I wanted nothing more than to bring our baby into this world and embrace my new role as father. Perhaps when Luktuv has come to her senses -- for she refuses to come out of her room -- we can have rational discourse about our future. I do not, however, retain much hope. Entry 7: Imprisoned! Imprisoned in my own home! While I slept, Luktuv locked me in my own private chambers. She called to me through the doors, told me of her plan to escape with our unborn child. She means to keep my baby from me! When I get free, I will find the traitorous whore and rip the child from her very womb! Entry 8: Two weeks. Two weeks have passed since Luktuv locked me in my quarters. Try as I might, I cannot free myself. I cannot breach the doors! If I don't feed soon, I feel I will go mad. Entry 9: Food blood blood blood blood I need it I need blood need blood Entry 10: ..."},
    '0003001b': {'editor_id': 'MS47ReverseInvisibilityScroll', 'first_line': "Ancotar's Reverse Invisibility"},
    '00066d69': {'editor_id': 'MS12PalePassMap', 'first_line': ''},
    '000982ef': {'editor_id': 'TG01GrayFoxWantedPoster', 'first_line': 'The Gray Fox'},
    '0006bd47': {'editor_id': 'Broadsheet01Doomstones', 'first_line': "QUILL-WEAVE PLANS NEW 'DOOMSTONES' CYCLE"},
    '0001c162': {'editor_id': 'MS12DiaryCopy', 'first_line': 'Day Three'},
}


def parse_scroll_flags(path: Path) -> dict[str, dict]:
    rows = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        m = re.match(r"^(0x[0-9A-Fa-f]{8})\s+(\d+)\s+(\d+)\s+(strict|provisional)\s+(book|scroll)\s+(.+)$", line)
        if m:
            fid = f"{int(m.group(1), 16):08x}"
            rows[fid] = {
                "flags": int(m.group(2)),
                "img_count": int(m.group(3)),
                "class": m.group(4),
                "layout": m.group(5),
                "name": m.group(6).strip(),
            }
    return rows


def parse_pages(path: Path) -> dict[str, int]:
    pages = {}
    last = None
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        m = re.search(r"paginate: bodyChars=\d+.*?lines=(\d+) pages=(\d+)", line)
        if m:
            last = int(m.group(2))
        m = re.search(r"Book opened: 0x([0-9A-Fa-f]+)", line)
        if m and last is not None:
            pages[f"{int(m.group(1), 16):08x}"] = last
            last = None
    return pages


def build_rows() -> list[list[str]]:
    flags = parse_scroll_flags(SCROLL_FLAGS)
    pages = parse_pages(PAGES_LOG)
    if len(flags) != 35 or len(pages) != 35:
        raise ValueError(f"books source counts flags={len(flags)} pages={len(pages)}")
    rows = []
    for fid in sorted(flags):
        sf = flags[fid]
        em = ESM_FIELDS[fid]
        is_scroll = sf["flags"] & 0x01
        if bool(is_scroll) != (sf["layout"] == "scroll"):
            raise ValueError(f"layout/flags mismatch {fid}")
        if sf["img_count"] and sf["class"] != "provisional":
            raise ValueError(f"img/class mismatch {fid}")
        if not sf["img_count"] and sf["class"] != "strict":
            raise ValueError(f"class/img mismatch {fid}")
        rows.append([
            fid, em["editor_id"], f"0x{sf['flags']:02x}", sf["class"],
            str(pages[fid]), "1" if fid in HAS_HR else "0",
            str(sf["img_count"]), str(is_scroll), FONT, em["first_line"], EVIDENCE,
        ])
    return rows


def validate_rows(rows: list[list[str]]) -> list[str]:
    errors = []
    if len(rows) != 35:
        errors.append(f"expected 35 rows, got {len(rows)}")
    if len({r[0] for r in rows}) != len(rows):
        errors.append("duplicate formid")
    if sum(r[3] == "strict" for r in rows) != 25 or sum(r[3] == "provisional" for r in rows) != 10:
        errors.append("strict/provisional split != 25/10")
    if sum(r[7] == "1" for r in rows) != 20:
        errors.append("scroll count != 20")
    hr = {r[0] for r in rows if r[5] == "1"}
    if hr != HAS_HR:
        errors.append(f"hr set mismatch: {sorted(hr)}")
    for r in rows:
        if not re.fullmatch(r"[0-9a-f]{8}", r[0]): errors.append(f"bad formid {r[0]}")
        if not r[1]: errors.append(f"empty editor_id {r[0]}")
        if not re.fullmatch(r"0x[0-9a-f]{2}", r[2]): errors.append(f"bad flags {r[0]}")
        if r[3] not in ("strict", "provisional"): errors.append(f"bad class {r[0]}")
        if not r[4].isdigit(): errors.append(f"bad pages {r[0]}")
        if r[5] not in ("0", "1") or r[7] not in ("0", "1"): errors.append(f"bad bool {r[0]}")
        if not r[6].isdigit(): errors.append(f"bad img_count {r[0]}")
        if not r[8] or not r[10]: errors.append(f"empty font/evidence {r[0]}")
    # known regression expectations
    for fid in ("00003aa3", "000228f1"):
        row = next((r for r in rows if r[0] == fid), None)
        if row is None or row[4] != "2":
            errors.append(f"650 image book pages != 2: {fid}")
    for fid in sorted(HAS_HR):
        row = next((r for r in rows if r[0] == fid), None)
        if row is None or row[5] != "1":
            errors.append(f"missing has_hr: {fid}")
    return errors


def main(argv=None) -> int:
    try:
        rows = build_rows()
    except Exception as exc:
        print(f"books.tsv: ERROR: {exc}", file=sys.stderr)
        return 2
    return common.run_generator("books.tsv", HEADERS, rows, validate_rows, argv)


if __name__ == "__main__":
    raise SystemExit(main())
