"""Fentanyl codegen helper package (libclang classifier).

The Jinja2 template layer (render_jinja.py + templates/) is retired:
routing/facade surfaces are rendered by ``tools/codegen-rs`` and gated
by ``just codegen-rs-parity``. Only the libclang-based header
classifier (classify_types.py) remains active here.
"""
