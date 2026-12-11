# 1a is inert on device (measured 2026-12-11 18:24-18:35)

## Fact: the 1a patch never reaches its wrap code

`paginate()` returns before `wrapText()` because the panel has no geometry:

```
UIPanel default size          = (100, 100)          # ui_component.cpp:13
getContentSize()              = (80, 40)            # size - 2*contentMargin(10),
                                                    #   size.y - titleBarHeight(40) - 2*10
getLinesPerPage()             = (40 - 44 - 48) / 26 = -2   # ui_book_reader.cpp:383
paginate(): if (linesPerPage <= 0) { pages.push_back(body); return; }   # :205
```

No renderer call sets `size`/`position` on `bookReaderUI`
(`grep -rn "bookReaderUI" app/src/main/cpp` -> only `setScreenSize`, `openBook`,
`render`, `isVisible`).

## Negative control for "0 paginate logs"

```
unzip -p app/build/outputs/apk/debug/app-debug.apk lib/arm64-v8a/libnative-lib.so > /tmp/opencode/libnative-lib.so
strings /tmp/opencode/libnative-lib.so | grep -c "paginate: bodyChars"        # -> 1
strings /tmp/opencode/libnative-lib.so | grep -c "startChar=%zu endChar=%zu"  # -> 1
```

The installed APK is the new one (`lastUpdateTime=2026-12-11 18:19:54`) and it
contains the format strings, so the absence of the log line means the branch was
not taken, not that the build is old. Logcat itself was capturing: the same
timestamps carry `Renderer: Book opened: ...`.

```
12-11 18:24:40.293  I Renderer: Book opened: 0x0008DC4A 'Crumpled Piece of Paper' (159 chars)
12-11 18:34:20.626  I Renderer: Book opened: 0x0008DC4A 'Crumpled Piece of Paper' (159 chars)
12-11 18:34:59.908  I Renderer: Book opened: 0x0006B5C0 'Letter' (214 chars)
12-11 18:30:52.680  I Renderer: Book opened: 0x0006B5D3 'Handbill' (149 chars)
```

`paginate:` lines in the same window: 0.

## Fact: observed output is one page, unwrapped

- Book 1 `0x0008DC4A`: 3 drawn lines (its own `<br>` breaks), footer `1 / 1`.
- Book 2 `0x0006B5C0`: 1 drawn line, 214 chars on one line, footer `1 / 1`.
- Book 3 `0x0006B5D3`: 1 drawn line, 149 chars on one line, footer `1 / 1`.

Text sits at `getContentPosition()` + 44 px = (10, 94) and the footer at
(10, 56), because the panel is 100x100 at (0,0). The body runs off the screen.

Screenshots (same APK, same procedure, s=1.175, app=1920x1128):

| file | state |
|---|---|
| `30_before_book1_0x0008DC4A.png` | before, book 1 |
| `31_before_book2_0x0006B5C0.png` | before, book 2 |
| `32_before_book3_0x0006B5D3.png` | before, book 3 |
| `40_after_book1_0x0008DC4A.png` | after, book 1 |
| `41_after_book2_0x0006B5C0.png` | after, book 2 |
| `42_after_book3_0x0006B5D3.png` | after, book 3 |

## Canon the wrap must use (book_menu.xml)

```
<user4>                      # page width
  <copy> 260 </copy>
  <onlyifnot src="me()" trait="user0"/>
  <add> 510 </add>
</user4>
<user5> 1 </user5>           # font
<user7> 32 </user7>          # lineheight

<rect name="book_page_1_window">  <width> user4 </width> <height> 600 </height>
                                  <x> 45 </x> <y> 45 </y>
  <text name="book_page_1_text">
    <ishtml> true </ishtml>
    <wrapwidth> <copy src="BookMenu" trait="user4"/> </wrapwidth>
    <wraplimit> 680 </wraplimit>     # dead in the original (canon), do not implement
    <font> <copy src="BookMenu" trait="user5"/> </font>
```

`user0` is `false = scroll, true = book`, so a BOOK gets `user4 = 0 + 510 = 510`
and a scroll gets `260 + 510 = 770`.

## Consequence

1a (horizontal pixel wrap) has not been exercised at all. Before == after by
construction. Line-index comparison against an oracle cannot start until
`paginate()` receives a width and a positive `linesPerPage`.
