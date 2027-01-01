<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# narry on Nimony 6

```yaml
did:
  - {kind: added, part: ci, what: "The Nimony pin is a release, 6.0.0, and no longer a commit"}
  - {kind: found, part: tools, what: "narry can be built on Nimony without a C compiler"}
```

## Point

Nimony 6.0.0, the first stable release of the new Nim compiler (29 December 2026), builds narry with no change to the library, and all the tests pass. narry can now also be built without a C compiler.

## Facts

- The announcement promises that code that compiles with 6.0.0 keeps compiling with the releases of the 6 line. So the pin becomes a release of Nimony (decision 0137, proposed).
- narry relies on the inside of Nimony in two places, which can still change: it reads the count of owners from memory, and its plugins use the compiler's modules.
- The changelog names fourteen changes in the language that can make Nimony refuse a program. None asked for a change in narry.
- The programs that show where Nim 2 and Nimony differ give the same answers; in two, a line number in an error moved. The workarounds stay.
- `nimony n`, without a C compiler: the tests build in 31 seconds, against 53 through C (lower is better), and run in 16 against 7. One run each, without `-d:release`.
- Its programs are slower in most cases than those through C, both with `-d:release`; `floor`, `ceil` and `trunc` of a million numbers are faster. The median case takes 1.65 times as long on 10 items, 2.69 on 1,000, 1.97 on a million. The matrix product of 400 by 400 takes 46 times as long, because the fast one is written in C. The sum of a million bools takes 133 times as long.
- WebAssembly and JavaScript through Nimony: narry does not compile as it is, because `std/macros` does not compile there. With the macro's code put in by hand in a copy, 35 of 46 test files pass in Node; 10 stop the tool `jorogumo`; 1 stops when it runs.
- Speed through C: no difference from the old pin in the median case. Single cases moved both ways.
- Nimony is now a download (13 MB for Linux, about two seconds). A build from the source took five to ten minutes.
- GitHub's machines now also run the tests with `nimony n`, about a minute more.

## Terms

- Pin: the one version of Nimony that narry is tested with.
- `nimony c`, `n`, `w`, `j`, `l`: build through C, write machine code, WebAssembly, JavaScript, build through LLVM.
- `jorogumo`: the tool of Nimony that writes the WebAssembly and the JavaScript.

## Not known

- The cause of the internal error in `jorogumo`; there is no small program that shows it.
- The speed of narry in WebAssembly through Nimony.
- Why single cases of the benchmark moved.
- `nimony l`: clang 18 does not accept what Nimony writes, so nothing was tested with it.

## Links

- `speed.json`, `builds.json`, `web.json`, `speed.nim`, `web.sh`, beside this file
- [Announcement](https://nimony.org/version_6_0_0.html) and [changelog](https://nimony.org/version_6_0_0-changelog.html)
- [Nim 2 and Nimony](https://pietroppeter.github.io/narry/two-compilers/)
- [Upstream debt](https://pietroppeter.github.io/narry/upstream/)
- [Ideas](https://pietroppeter.github.io/narry/ideas/)
