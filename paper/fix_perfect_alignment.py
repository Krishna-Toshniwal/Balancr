import re

tikz_code = r'''\begin{figure}[t]
\centering
\resizebox{\columnwidth}{!}{
\begin{tikzpicture}[
    >=Stealth,
    font=\small,
    % Outer container cards: all strictly locked to 7.4cm width and centered at x = 0
    layercard/.style={
        rectangle, 
        rounded corners=5pt, 
        draw=black!45, 
        dashed,
        fill=black!1.5, 
        inner sep=0pt
    },
    inbox/.style={
        rectangle, 
        rounded corners=3.5pt, 
        draw=blue!75!black, 
        fill=blue!8, 
        thick, 
        minimum width=3.0cm, 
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
        minimum width=6.5cm, 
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
        minimum width=7.4cm, 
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
  % Center axis at x = 0
  \node[inbox] (mix) at (-1.75, 5.0) {Unmastered Mix $\bm{x}[n]$};
  \node[inbox] (ref) at ( 1.75, 5.0) {Target Reference $\bm{y}[n]$};
  
  \node[optbox] (diffdsp) at (0, 3.85) {
      \textbf{Diff-DSP Optimizer (PyTorch / ADAM)}\\[3pt]
      $\min_{\bm{\Theta}} \Big( \lambda_{\text{MSS}} \mathcal{L}_{\text{MSS}} + \lambda_{\text{LUFS}} \mathcal{L}_{\text{LUFS}} + \lambda_{\text{Crest}} \mathcal{L}_{\text{Crest}} \Big)$
  };
  \draw[arr] (mix.south) -- (mix.south |- diffdsp.north);
  \draw[arr] (ref.south) -- (ref.south |- diffdsp.north);

  % Layer 1 Boundary: Perfectly centered at x = 0, width = 7.4cm
  \begin{scope}[on background layer]
    \node[layercard, minimum width=7.4cm, minimum height=2.45cm] (layer1) at (0, 4.35) {};
  \end{scope}
  \node[font=\scriptsize\bfseries, text=black!75, anchor=south, yshift=3pt] 
        at (layer1.north) {LAYER 1: OFFLINE DIFFERENTIABLE OPTIMIZATION};

  % ================= LAYER 2: SERIALIZATION BRIDGE =================
  % Perfectly centered at x = 0, width = 7.4cm
  \node[bridgebox] (bridge) at (0, 2.25) {
      \textbf{Lock-Free Serialization Bridge (Layer 2)}\\[2.5pt]
      Optimal Parameters $\bm{\Theta}^* \xrightarrow{\;\;\text{JSON / APVTS}\;\;}$ Native Audio Thread
  };
  \draw[syncarr] (layer1.south) -- (bridge.north);
  \node[labelbadge, text=teal!90!black] at ($(layer1.south)!0.5!(bridge.north)$) {$\bm{\Theta}^*$ Weight Serialization};

  % ================= LAYER 3: REAL-TIME DSP ENGINE =================
  % Audio path centered at x = -0.65cm
  \node[portbox] (audioin)  at (-0.65,  0.80) {Audio In $\bm{x}[n]$ \;\textmd{(from DAW Host, 48/96\,kHz)}};
  \node[dspbox]  (eq)       at (-0.65, -0.25) {5-Band Parametric EQ ($H_{\text{EQ}}(z)$)};
  \node[dspbox]  (mb)       at (-0.65, -1.30) {3-Band 4th-Order LR-4 Multiband Dynamics};
  \node[dspbox]  (sat)      at (-0.65, -2.35) {Tanh Harmonic Saturation \& M/S Imager};
  \node[dspbox]  (lim)      at (-0.65, -3.40) {Lookahead True-Peak Limiter ($-0.1\text{ dBTP}$)};
  \node[portbox] (audioout) at (-0.65, -4.45) {Mastered Out $\hat{\bm{y}}[n]$ \;\textmd{(to DAW Master / Monitors)}};

  % Audio flow throughout DSP chain (100% strictly vertical along x = -0.65cm)
  \draw[audioarr] (audioin) -- (eq);
  \draw[audioarr] (eq) -- (mb);
  \draw[audioarr] (mb) -- (sat);
  \draw[audioarr] (sat) -- (lim);
  \draw[audioarr] (lim) -- (audioout);

  % Layer 3 Background Card: Perfectly centered at x = 0, width = 7.4cm
  \begin{scope}[on background layer]
    \node[layercard, minimum width=7.4cm, minimum height=6.05cm] (layer3) at (0, -1.82) {};
  \end{scope}
  \node[font=\scriptsize\bfseries, text=black!75, anchor=north, yshift=-4pt] 
        at (layer3.south) {LAYER 3: NATIVE C++ AUDIO DSP \& VST3 PLUGIN};

  % ================= PARAMETER CONTROL BUS =================
  % Placed at mathematically exact x = +2.65cm
  \coordinate (bus_top) at ( 2.65, 1.81);
  \coordinate (bus_eq)  at ( 2.65, -0.25);
  \coordinate (bus_mb)  at ( 2.65, -1.30);
  \coordinate (bus_sat) at ( 2.65, -2.35);
  \coordinate (bus_lim) at ( 2.65, -3.40);

  % 100% strictly vertical bus line at x = 2.65cm
  \draw[busline] (bus_top) -- (bus_lim);

  % 100% strictly horizontal branch arrows into DSP blocks (from x = 2.65cm to x = 1.80cm)
  \draw[syncarr] (bus_eq)  -- node[above=-2pt, font=\tiny\bfseries, teal!90!black] {$\bm{\theta}_{\text{EQ}}$} (eq.east);
  \draw[syncarr] (bus_mb)  -- node[above=-2pt, font=\tiny\bfseries, teal!90!black] {$\bm{\theta}_{\text{MB}}$} (mb.east);
  \draw[syncarr] (bus_sat) -- node[above=-2pt, font=\tiny\bfseries, teal!90!black] {$\bm{\theta}_{\text{Sat}}$} (sat.east);
  \draw[syncarr] (bus_lim) -- node[above=-2pt, font=\tiny\bfseries, teal!90!black] {$\bm{\theta}_{\text{Lim}}$} (lim.east);

  % Parameter Smoothing Badge (Centered on the bus at x = 2.65cm between Layer 2 and Layer 3)
  \node[labelbadge, text=teal!90!black, font=\scriptsize\bfseries] at (2.65, 1.50) {Atomic Smoothing ($\tau \approx 20\text{ ms}$)};

\end{tikzpicture}
}
\vspace{-3pt}
\caption{System architecture of Balancr across offline Diff-DSP and real-time VST3 engine.}\label{fig:arch}
\end{figure}'''

tex_path = r'D:\research_paper\balancr_paper_pict_format.tex'
tex = open(tex_path, 'r', encoding='utf-8').read()
new_tex = re.sub(r'\\begin\{figure\}\[t\].*?\\end\{figure\}', lambda m: tikz_code, tex, count=1, flags=re.DOTALL)
open(tex_path, 'w', encoding='utf-8').write(new_tex)
print('Updated TeX with absolute symmetrical coordinate layout.')
