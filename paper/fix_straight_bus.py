import re

# Exact mathematical alignment for the parameter bus
# Using [xshift=0.7cm] eq.east for ALL bus coordinates guarantees 100% vertical alignment (x = const)
tikz_code = r'''\begin{figure}[t]
\centering
\resizebox{\columnwidth}{!}{
\begin{tikzpicture}[
    >=Stealth,
    font=\small,
    % Outer container cards with identical width (7.3cm)
    layercard/.style={
        rectangle, 
        rounded corners=5pt, 
        draw=black!45, 
        dashed,
        fill=black!1.5, 
        inner sep=9pt
    },
    inbox/.style={
        rectangle, 
        rounded corners=3.5pt, 
        draw=blue!75!black, 
        fill=blue!8, 
        thick, 
        minimum width=3.15cm, 
        minimum height=0.65cm, 
        align=center,
        font=\footnotesize
    },
    optbox/.style={
        rectangle, 
        rounded corners=4pt, 
        draw=orange!85!black, 
        fill=orange!10, 
        thick, 
        minimum width=6.7cm, 
        minimum height=1.05cm, 
        align=center, 
        inner ysep=6pt,
        font=\footnotesize
    },
    bridgebox/.style={
        rectangle, 
        rounded corners=4pt, 
        draw=teal!85!black, 
        fill=teal!9, 
        thick, 
        minimum width=7.3cm, 
        minimum height=0.88cm, 
        align=center, 
        inner ysep=5pt,
        font=\footnotesize
    },
    dspbox/.style={
        rectangle, 
        rounded corners=3.5pt, 
        draw=yellow!65!black, 
        fill=yellow!13, 
        thick, 
        minimum width=4.9cm, 
        minimum height=0.68cm, 
        align=center, 
        inner ysep=4pt,
        font=\footnotesize
    },
    portbox/.style={
        rectangle, 
        rounded corners=3.5pt, 
        draw=blue!80!black, 
        fill=blue!12, 
        thick, 
        minimum width=4.9cm,
        minimum height=0.62cm,
        align=center,
        font=\footnotesize\bfseries
    },
    % Arrow styling
    arr/.style={-{Stealth[length=1.4mm, width=1.1mm]}, thick, black!70},
    audioarr/.style={-{Stealth[length=1.6mm, width=1.3mm]}, thick, blue!85!black},
    syncarr/.style={-{Stealth[length=1.5mm, width=1.2mm]}, thick, dashed, teal!85!black},
    busline/.style={thick, dashed, teal!85!black},
    labelbadge/.style={fill=white, draw=teal!65!black, thin, rounded corners=2.5pt, inner sep=2.2pt, font=\scriptsize\bfseries}
]

  % ================= LAYER 1: OFFLINE OPTIMIZATION =================
  \node[inbox] (mix) {Unmastered Mix $\bm{x}[n]$};
  \node[inbox, right=0.4cm of mix] (ref) {Target Reference $\bm{y}[n]$};
  
  \node[optbox, below=0.55cm of $(mix)!0.5!(ref)$] (diffdsp) {
      \textbf{Diff-DSP Optimizer (PyTorch / ADAM)}\\[3pt]
      $\min_{\bm{\Theta}} \Big( \lambda_{\text{MSS}} \mathcal{L}_{\text{MSS}} + \lambda_{\text{LUFS}} \mathcal{L}_{\text{LUFS}} + \lambda_{\text{Crest}} \mathcal{L}_{\text{Crest}} \Big)$
  };
  \draw[arr] (mix.south) -- (mix.south |- diffdsp.north);
  \draw[arr] (ref.south) -- (ref.south |- diffdsp.north);

  \begin{scope}[on background layer]
    \node[layercard, fit=(mix) (ref) (diffdsp), minimum width=7.3cm, inner sep=9pt] (layer1) {};
  \end{scope}
  \node[font=\scriptsize\bfseries, text=black!75, anchor=south, yshift=3pt] 
        at (layer1.north) {LAYER 1: OFFLINE DIFFERENTIABLE OPTIMIZATION};

  % ================= LAYER 2: SERIALIZATION BRIDGE =================
  \node[bridgebox, below=0.88cm of layer1] (bridge) {
      \textbf{Lock-Free Serialization Bridge (Layer 2)}\\[2.5pt]
      Optimal Parameters $\bm{\Theta}^* \xrightarrow{\;\;\text{JSON / APVTS}\;\;}$ Native Audio Thread
  };
  \draw[syncarr] (layer1.south) -- (bridge.north);
  \node[labelbadge, text=teal!90!black] at ($(layer1.south)!0.5!(bridge.north)$) {$\bm{\Theta}^*$ Weight Serialization};

  % ================= LAYER 3: REAL-TIME DSP ENGINE =================
  % Audio Stream Input Port (Left shifted by 0.85cm to leave room for parameter bus)
  \node[portbox, below=0.98cm of bridge, xshift=-0.85cm] (audioin) {Audio In $\bm{x}[n]$ \;\textmd{(from DAW Host, 48/96\,kHz)}};
  
  \node[dspbox, below=0.42cm of audioin] (eq) {5-Band Parametric EQ ($H_{\text{EQ}}(z)$)};
  \node[dspbox, below=0.42cm of eq] (mb) {3-Band 4th-Order LR-4 Multiband Dynamics};
  \node[dspbox, below=0.42cm of mb] (sat) {Tanh Harmonic Saturation \& M/S Imager};
  \node[dspbox, below=0.42cm of sat] (lim) {Lookahead True-Peak Limiter ($-0.1\text{ dBTP}$)};
  
  % Mastered Output Port
  \node[portbox, below=0.42cm of lim] (audioout) {Mastered Out $\hat{\bm{y}}[n]$ \;\textmd{(to DAW Master / Monitors)}};

  % Audio flow throughout DSP chain (100% strictly vertical)
  \draw[audioarr] (audioin) -- (eq);
  \draw[audioarr] (eq) -- (mb);
  \draw[audioarr] (mb) -- (sat);
  \draw[audioarr] (sat) -- (lim);
  \draw[audioarr] (lim) -- (audioout);

  % ================= MATHEMATICALLY STRICT VERTICAL BUS =================
  % All bus coordinates are locked to the EXACT same X-coordinate: ([xshift=0.72cm] eq.east)
  \coordinate (bus_top) at ([xshift=0.72cm] eq.east |- bridge.south);
  \coordinate (bus_eq)  at ([xshift=0.72cm] eq.east);
  \coordinate (bus_mb)  at ([xshift=0.72cm] eq.east |- mb.east);
  \coordinate (bus_sat) at ([xshift=0.72cm] eq.east |- sat.east);
  \coordinate (bus_lim) at ([xshift=0.72cm] eq.east |- lim.east);

  % Perfectly straight vertical line (x = const from bridge.south down to lim)
  \draw[busline] (bus_top) -- (bus_lim);

  % Perfectly horizontal branch arrows into DSP blocks (y = const)
  \draw[syncarr] (bus_eq)  -- node[above=-2pt, font=\tiny\bfseries, teal!90!black] {$\bm{\theta}_{\text{EQ}}$} (eq.east);
  \draw[syncarr] (bus_mb)  -- node[above=-2pt, font=\tiny\bfseries, teal!90!black] {$\bm{\theta}_{\text{MB}}$} (mb.east);
  \draw[syncarr] (bus_sat) -- node[above=-2pt, font=\tiny\bfseries, teal!90!black] {$\bm{\theta}_{\text{Sat}}$} (sat.east);
  \draw[syncarr] (bus_lim) -- node[above=-2pt, font=\tiny\bfseries, teal!90!black] {$\bm{\theta}_{\text{Lim}}$} (lim.east);

  % Layer 3 Background Card
  \begin{scope}[on background layer]
    \node[layercard, fit=(audioin) (lim) (audioout) (bus_eq) (bus_lim), minimum width=7.3cm, inner sep=9pt] (layer3) {};
  \end{scope}
  \node[font=\scriptsize\bfseries, text=black!75, anchor=north, yshift=-4pt] 
        at (layer3.south) {LAYER 3: NATIVE C++ AUDIO DSP \& VST3 PLUGIN};

  % Parameter Smoothing Badge (Centered on the exact bus x-coordinate)
  \node[labelbadge, text=teal!90!black, font=\scriptsize\bfseries] 
        at ($(bus_top)!0.5!([xshift=0.72cm] eq.east |- layer3.north)$) {Atomic Smoothing ($\tau \approx 20\text{ ms}$)};

\end{tikzpicture}
}
\vspace{-3pt}
\caption{System architecture of Balancr across offline Diff-DSP and real-time VST3 engine.}\label{fig:arch}
\end{figure}'''

tex_path = r'D:\research_paper\balancr_paper_pict_format.tex'
tex = open(tex_path, 'r', encoding='utf-8').read()
new_tex = re.sub(r'\\begin\{figure\}\[t\].*?\\end\{figure\}', lambda m: tikz_code, tex, count=1, flags=re.DOTALL)
open(tex_path, 'w', encoding='utf-8').write(new_tex)
print('Updated TeX with mathematically locked vertical bus.')
