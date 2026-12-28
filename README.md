<p align="center"><img src="screenshots/logo.png" alt="Abliterator 2026 logo" width="96"></p>
<h1 align="center">Abliterator 2026</h1>
<p align="center">Command line toolkit that strips refusal behaviour from local Hugging Face models with norm-preserving orthogonal projection</p>
<p align="center"><b>Abliterator 2026 1.0.0 — free download for Windows 10/11 (full version, offline installer, x64) · Updated December 2026</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-BSD--3--Clause-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-1.0.0-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_abliterator-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

Abliterator is a Python toolkit for abliteration: removing refusal behavior from a language model by editing its weights instead of prompting around it. The jwest33/abliterator repository wraps the whole workflow in an interactive command line application called abliterate. You point it at a local Hugging Face checkpoint, pick how many harmful and harmless prompt pairs to measure, and the tool computes the refusal direction and projects it out of the weight matrices. Version 1.0.0 is current, the code is open source on GitHub, and it runs on Windows with Python 3.10 or newer.

On first launch a setup wizard asks where models are stored, where abliterated checkpoints should be written and which precision to default to. After that the main menu shows a system panel on the right (GPU model, VRAM, RAM) and six actions on the left: Abliterate Model, Test Model, Compare Models, Evaluate Refusal, Export to GGUF and Settings. Abliterate Model scans the configured folders for Transformers checkpoints, marks ones that already have an abliterated twin with [A], and then collects the output folder, prompt count (30 pairs by default), direction multiplier (1.0 is full strength), norm preservation and the option to use only prompts the model actually refuses.

The math follows Arditi et al. (2024), where refusal in chat models is shown to be mediated by a single direction in activation space. Hidden states for harmful and harmless prompts are compared, the mean difference gives direction d, and the update W - (W . d) d^T removes that component from each weight matrix. Norm preservation rescales the matrix back to its original Frobenius norm, which keeps activation magnitudes stable. Three optional refinements cover harder models: winsorization clips outlier activations at the 99.5th percentile (the usual fix for Gemma), null-space constraints project the update into the null space of capability activations as in AlphaEdit, and adaptive layer weighting applies a Gaussian curve centered at 60 percent of model depth with a 20 percent spread.

Testing lives in the same menu. Quick Test sends five default prompts with refusal detection, Custom Prompt sends one prompt of your choice, Compare Models loads the original and abliterated checkpoint side by side, and Evaluate Refusal runs the full harmful and harmless sets and writes refusal rates into timestamped JSON files. Export to GGUF hands the checkpoint to llama.cpp's converter and quantizer and supports Q4_K_M, Q5_K_M, Q8_0 and F16, adding an mmproj file on vision-language models. A second entry point called feature-surgery ships in the same package for working on individual features rather than whole refusal directions.

## Screenshots

![Abliterator command line main menu with the system info panel showing GPU, VRAM and RAM, and entries for Abliterate Model, Test Model, Compare Models, Evaluate Refusal, Export to GGUF and Settings](screenshots/abliterator-2026-1.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_abliterator-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features


- **Menu driven CLI:** Running abliterate opens the main menu with a live system panel (GPU, VRAM, RAM) and entries for Abliterate Model, Test Model, Compare Models, Evaluate Refusal, Export to GGUF and Settings. The first run walks through a setup wizard for model folders, output directory and default precision.
- **Refusal direction calculation:** Harmful and harmless prompts are passed through the model, activations are compared and the mean difference gives direction d. Prompt Filter drops the pairs the model does not refuse, so the direction is built from real refusals. Prompt count defaults to 30 pairs and the direction multiplier scales how hard the projection is applied.
- **Norm-preserving orthogonal projection:** Each weight matrix loses the component aligned with d: W - (W . d) d^T. The result is then scaled back to the original Frobenius norm, which keeps activation magnitudes stable and avoids the drift that plain projection causes on some checkpoints.
- **Winsorization:** For models with extreme activations, Gemma being the usual example, activations are clamped at the 99.5th percentile before the direction is computed. It is an advanced option in the configuration step and off by default.
- **Null-space constraints:** Adapted from AlphaEdit, the update is projected into the null space of capability activations collected from math, coding and reasoning prompts (SVD, then P_null = I - V V^T, then delta W times P_null). The point is to leave answers on preserved prompts unchanged while refusal still goes away.
- **Adaptive layer weighting:** Refusal concentrates in middle and later layers, so strength follows a Gaussian curve centered at 60 percent of depth with a spread of 20 percent of layers. Layers far from that band receive less of the projection.
- **Evaluation and compare:** Evaluate Refusal reports the refusal rate on harmful prompts and the false refusal rate on harmless ones, saved as timestamped JSON into the eval folder. Compare Models puts the original and abliterated model side by side for the same prompt, and Quick Test runs five prompts with refusal detection.
- **GGUF export:** Export to GGUF converts the abliterated checkpoint for llama.cpp, Ollama or LM Studio in Q4_K_M, Q5_K_M, Q8_0 or F16. Vision-language checkpoints get an mmproj file alongside the quantized model. The step calls llama.cpp tools, so their path is set once in Settings.

## What's new in 1.0.0

- **Menu driven CLI**
- **Refusal direction calculation**
- **Norm-preserving orthogonal projection**
- **Winsorization**

## How to install

1. Install Python 3.10 or newer, open PowerShell and clone the repository: git clone https://github.com/jwest33/abliterator.git, then cd abliterator. Create an environment with python -m venv .venv and activate it with .venv\Scripts\Activate.ps1.
2. Install the package in editable mode with pip install -e . (use pip install -e .[mistral] if you plan to convert Mistral-family tokenizers). PyTorch pulls CUDA support on its own when a compatible card is present; on CPU-only machines the install works but runs are slow.
3. Run abliterate. The first start opens the setup wizard: add model directories that contain Hugging Face checkpoints, pick the output folder for abliterated models and choose float16 or bfloat16 as the default precision. Settings can change all three later.
4. Choose Abliterate Model, select the checkpoint, confirm the output path (default ./abliterate/abliterated_models/<model>-abliterated) and set the configuration: prompt pairs, direction multiplier, norm preservation and refusal filtering. Open Advanced Options to enable winsorization, null-space constraints or adaptive layer weighting.
5. Wait for the run to finish, then use Test Model and Evaluate Refusal to check the result: run a quick test, send a custom prompt, or run the full evaluation that saves refusal rates as JSON. Compare Models shows original and abliterated answers side by side.
6. For llama.cpp, Ollama or LM Studio, open Export to GGUF, choose Q4_K_M, Q5_K_M, Q8_0 or F16, and let it call convert_hf_to_gguf.py and llama-quantize. Point Settings at your llama.cpp folder first if it is not on PATH.
7. To update, pull the repository with git pull and rerun pip install -e . inside the same virtual environment. Saved evaluations stay in the configured eval folder across updates.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit | Windows 11 with the current NVIDIA driver |
| Python | 3.10, 3.11 or 3.12 | 3.12 in a virtual environment |
| GPU | Optional. CUDA card for practical run times; falls back to CPU | NVIDIA GPU with 16 GB VRAM or more |
| Memory (RAM) | 16 GB for 7B-8B checkpoints | 32 GB or more for 13B-14B models |
| Disk Space | Space for the base checkpoint plus one abliterated copy | SSD with 40 GB free for a 14B float16 model |
| Python packages | torch, transformers, safetensors, huggingface_hub, rich, questionary, click, tqdm, psutil | Installed with pip inside the project virtual environment |
| llama.cpp | Optional, needed only for Export to GGUF | convert_hf_to_gguf.py and llama-quantize on PATH |

## Compatibility

- Windows 10 and Windows 11 x64 with Python 3.10, 3.11 or 3.12; the same code runs on macOS and Linux
- Hugging Face Transformers checkpoints loaded through transformers and safetensors, with safetensors weights recommended
- NVIDIA CUDA GPUs through PyTorch; CPU fallback works for small models and does not need a GPU
- Gemma checkpoints with Winsorization enabled for outlier activations
- Mistral tokenizers through the optional mistral-common extra (pip install -e .[mistral])
- llama.cpp tools for GGUF export: convert_hf_to_gguf.py and llama-quantize
- Vision-language models during GGUF export, which emits an mmproj file next to the quantized weights

## FAQ

<details>
<summary>Is Abliterator free?</summary>

Yes. The source is public on GitHub at jwest33/abliterator under an open source license, and there is no paid tier or account. You need your own model weights and hardware.

</details>

<details>
<summary>What does abliteration actually do?</summary>

It estimates a direction in activation space that corresponds to refusal, then removes the part of each weight matrix that points along that direction. The edited weights answer harmful prompts the way they answer harmless ones. The technique comes from the 2024 paper Refusal in Language Models Is Mediated by a Single Direction.

</details>

<details>
<summary>Which models work with it?</summary>

Standard decoder-only Transformer checkpoints that load with transformers, including Llama and Qwen style models, and Gemma when Winsorization is turned on. MoE checkpoints and unusual architectures are not a supported target. The repository keeps the CLI generic rather than hardcoding one model family.

</details>

<details>
<summary>Do I need a GPU?</summary>

No, but it matters. A CUDA card cuts a run on a 7B-8B checkpoint from hours to minutes. CPU mode works with small models; plan on a lot of RAM and time for anything in the 13B range and up. The menu shows VRAM and RAM in its system panel so you can see what is available.

</details>

<details>
<summary>What is the direction multiplier?</summary>

How strongly the projection is applied. 1.0 removes the refusal component completely and is the default. Lower values such as 0.8 are gentler and leave more of the original behaviour intact, at the cost of a higher refusal rate after the run.

</details>

<details>
<summary>Where are settings and results stored?</summary>

The setup wizard writes model directories, the output folder, precision and the llama.cpp path into the tool's configuration. Evaluations are written as timestamped JSON files into the eval output folder you select. Abliterated checkpoints land in the output directory you confirm before the run.

</details>

<details>
<summary>Can I use null-space constraints and Winsorization together?</summary>

Yes. They are separate switches in Advanced Options. Winsorization changes how the direction is computed, null-space constraints change how the update is applied, and adaptive layer weighting changes where along depth the update lands. Enable them one at a time first so you can measure each effect in Evaluate Refusal.

</details>

<details>
<summary>Do I need llama.cpp for normal use?</summary>

Only for Export to GGUF. Abliteration, testing, comparison and evaluation run with PyTorch and transformers alone. Install llama.cpp separately, build or download the tools, and tell Settings where convert_hf_to_gguf.py and llama-quantize live.

</details>

<details>
<summary>Will removing refusal break the model?</summary>

It can cost some capability. The paper reports small drops on benchmarks, and aggressive settings (high multiplier without null-space constraints, or a direction computed from few prompts) make it worse. Evaluate Refusal on harmful and harmless sets plus a few of your own tasks before you adopt the checkpoint, and keep the original weights for comparison.

</details>

<details>
<summary>Where can I download Abliterator 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the Abliterator 2026 1.0.0 offline installer guide for Windows 10/11 (x64) with system requirements, screenshots and FAQ. Keywords: abliterator 2026 free download, abliterator 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_abliterator-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>


*Search tags: abliterator 2026 · abliterator 2026 free download · abliterator 2026 full version · abliterator 2026 offline installer · abliterator 2026 windows 11 · abliterator 2026 windows 10 · abliterator 2026 setup · abliterator 2026 x64*

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the BSD-3-Clause License. Copyright (c) 2026 Petr Svoboda.
