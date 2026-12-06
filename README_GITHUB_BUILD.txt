BUILD THE WINDOWS VST3 ON GITHUB

The workflow is now in the correct location:
.github/workflows/build-vst3.yml

If you already created the DeeSpeakerArray repository:
1. Open the repository on GitHub.
2. Upload the contents of this folder to the repository's main branch.
   Make sure the .github/workflows/build-vst3.yml file is included.
   If GitHub's upload page hides .github, create that file directly on GitHub
   using the exact path above and the contents of the file in this ZIP.
3. Open the Actions tab. The workflow should appear as
   "Build DeeSpeaker Array VST3 (Windows)".
4. Open it, choose Run workflow, then Run workflow again.
5. When the run finishes successfully, open the run and download the artifact
   named "DeeSpeaker-Array-Windows-VST3".
6. Extract the artifact ZIP. Copy the folder "DeeSpeaker Array.vst3" into:
   C:\\Program Files\\Common Files\\VST3\\
7. Restart Ableton Live and rescan VST3 plug-ins if needed.

You do not need to make the repository public for GitHub Actions to build it.
The plugin is an experimental original DSP approximation, not a clone of
DOTEC-AUDIO DeeSpeaker's proprietary algorithm.
