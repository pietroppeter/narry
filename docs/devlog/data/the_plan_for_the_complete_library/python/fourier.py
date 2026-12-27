# The fft extension, for the package of the post *narry for Python*: everywhere.sh adds these lines to its __init__.py, after linalg.py.


def _along(name):
    return staticmethod(lambda x, /, *, n=None, axis=-1, norm="backward": _one(name, x, n=n, axis=axis, norm=norm))


def _over(name):
    return staticmethod(lambda x, /, *, s=None, axes=None, norm="backward": _one(name, x, s=s, axes=axes, norm=norm))


def _shifted(name):
    return staticmethod(lambda x, /, *, axes=None: _one(name, x, axes=axes))


def _frequencies(name):
    def frequencies(n, /, *, d=1.0, dtype=None, device=None):
        x = _one(name, n=n, d=d)
        x = x if dtype is None else astype(x, dtype)
        return x if device is None else x.to_device(device)
    return staticmethod(frequencies)


class fft:
    fft, ifft, rfft, irfft, hfft, ihfft = map(_along, ("fft", "ifft", "rfft", "irfft", "hfft", "ihfft"))
    fftn, ifftn, rfftn, irfftn = map(_over, ("fftn", "ifftn", "rfftn", "irfftn"))
    fftshift, ifftshift = map(_shifted, ("fftshift", "ifftshift"))
    fftfreq, rfftfreq = map(_frequencies, ("fftfreq", "rfftfreq"))


# the standard adds a diagonal in the dtype it is asked for; the first version turned the table into it and let the sum widen it
linalg.trace = staticmethod(lambda x, /, *, offset=0, dtype=None:
                            _one("trace", x, offset=offset) if dtype is None else astype(_one("trace", astype(x, dtype), offset=offset), dtype))
