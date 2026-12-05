# Experimental regional palette previews

Deferred development tool, independent of the ROM build. Run locally from the repository root:

    python -m pip install Pillow==11.3.0
    python -m unittest discover -s tools/patina_palette -p 'test_*.py'
    python tools/patina_palette/generate.py --output palette-preview

The manual GitHub Actions workflow uploads a preview artifact, not a ROM or a commit. The workflow must be present on the default branch before GitHub exposes manual dispatch; select patina-stability when available. No push trigger.

The experiment uses a shared normal-palette index selection for front/back animation sheets and shiny palettes, with a common ochre Acid ramp across configured forms. Standard and GBA art are evaluated separately. It preserves pixel indices and dimensions and never writes into source assets by default. Explicit index selection and protection are supported. Hue hints are provisional, not reliable type or anatomical inference. All results require review. No automatic registration, icon/overworld recoloring, anatomical masks, banded patterns, general type inference, or cross-form semantic matching yet. Girafarig is an unchanged control until masks are implemented. Mega consistency is limited to shared hue hints and target ramps. Resume these features after the port is complete.
