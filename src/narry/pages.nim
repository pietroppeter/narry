## What a program in a web page needs and one on a computer does not, when its arrays are on the GPU of whoever reads the page
## (decision 0125). A page may not stop and wait, and the browser answers later:
##
##   await gpuReady()             # once, before the first array on bkGpu
##   let y = exp(-(x * x))        # as everywhere
##   await fetch(y)               # the numbers come while the page goes on
##   echo y                       # they are here
##
## Without `fetch` the last line still gives the numbers, and the page stands still until they are there.
when not defined(js): {.error: "narry/pages is for a program compiled with nim js".}
import std/asyncjs
import dispatch, backend
import backends/gpu except emptyGpuArray
export gpuReady, gpuName, gpuCounts, asyncjs

proc fetch*(a: Array): Future[void] {.async.} =
  ## Brings the numbers of an array over from the GPU while the page goes on. For an array of another backend there is nothing to do.
  if backend(a) == bkGpu: await gpuFetch(own(a, GpuArray))
