## The two procedures of docs/theme.nim that write the address, as they were on 31 December 2026.
proc assetHref*(name, pageFile: string): string =
  ## The link from a page (its HTML file) to a file the pages share, `docs/assets/<name>`.
  relativePath(assetsDir / name, absolutePath(pageFile).parentDir).replace('\\', '/')

proc assetHref*(name, pageFile, content: string): string =
  ## The same for a file that changes with the site, such as `site.css`: the address ends with a mark made from the content. A browser keeps
  ## such a file for a while, and would put the one of yesterday under the page of today; with another address it asks for the new one.
  assetHref(name, pageFile) & "?v=" & toHex(hash(content)).toLowerAscii[^8 .. ^1]
