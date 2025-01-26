"=============================================================================="
"                                                                              "
"                                                         :::      ::::::::    "
"    .vimrc                                             :+:      :+:    :+:    "
"                                                     +:+ +:+         +:+      "
"    By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+         "
"                                                 +#+#+#+#+#+   +#+            "
"    Created: 2024/12/30 16:51:59 by hadubois          #+#    #+#              "
"    Updated: 2024/12/30 17:02:30 by hadubois         ###   ########.fr        "
"                                                                              "
"=============================================================================="
" Configuration des plugins                                                    "
"=============================================================================="
" Avant toutes choses installer vim-plug ou autre gestionnaire de plugins
" curl -fLo ~/.vim/autoload/plug.vim --create-dirs \ https://raw.githubusercontent.com/junegunn/vim-plug/master/plug.vim

call plug#begin('~/.vim/plugged')

" Barre de status 'Airlines' + themes supplementaires
Plug 'vim-airline/vim-airline'
Plug 'vim-airline/vim-airline-themes'

" Theme 'jellybeans'
Plug 'https://github.com/nanotech/jellybeans.vim'

" Fzf permets de faire des recherches floues
Plug 'junegunn/fzf'
Plug 'junegunn/fzf.vim'
"" LeaderF pour des recherches floues plus performantes
"Plug 'Yggdroot/LeaderF'

" Explorateur de Fichier 'NerdTree'
Plug 'preservim/nerdtree'

"??
" Plug 'ludovicchabant/vim-gutentags'

call plug#end()

"=============================================================================="
" Personnalisation VIMRC                                                       "
"=============================================================================="

" Modification header 42
let g:user42 = 'hadubois'
let g:mail42 = 'hadubois@student.42.fr'

" Activer vim-airline
let g:airline_powerline_fonts = 1
"modifier le theme de vim airline
let g:airline_theme='jellybeans'

" Appliquer le color scheme Jellybeans
colorscheme slate

"" Lancer NERDTree automatiquement à l'ouverture de Vim
"autocmd vimenter * NERDTree | wincmd p
"" Ouvrir NERDT lorsqu'on ouvre un nouvel onglet
"autocmd Tabnew * NERDTree | wincmd l
"" Fermer NERDTree si c'est la seule fenêtre dans l'onglet
"autocmd BufEnter * if winnr('$') == 1 && exists('b:NERDTree') && !exists('b:NERDTreeClosed') | let b:NERDTreeClosed = 1 | quit | endif"
"afficher les numeros de ligne
set number

"afficher coloration syntaxique
syntax on

"engegister des qu'on change de window
set autowrite

"activer affichage elemets invisibles ex: \0, \t...
set list
"parametrer les characteres invisibles
set listchars=tab:>—,trail:·,eol:¬ ",space:·

"activer l'auto indentation
set autoindent
"activer l'indentation en fonction du fichier
filetype indent on
"activer l'indentation intelligente
set smartindent

"dire qu'un tab fait la taille de 4 espaces
set tabstop=4
"determiner le nb de tab lors des autos-indentation
set shiftwidth=4

"desactiver les fichiers swap
set noswapfile

"afficher le mode actuel
set showmode

"utiliser la souris dans tous les modes de vim
set mouse=a

"surligner la ligne ou est place le curseur
set cursorline

"afficher la commande en cours
set showcmd

" Parametrer la taille de la fenetre a 80 characteres
set textwidth=80
" Colorier la colonne apres textwidth +1
set colorcolumn=+1
" Activer wrap
set wrap

"previsualisation vim
set wildmenu

"activer mapleader avec char souhaite
"set mapleader='\'

"ignore case on search
"set ignorecase

"surligner lors des recherches
"set hlsearch

"=============================================================================="
" Raccourcis claviers                                                          "
"=============================================================================="
" Raccourci pour ouvrir NERDTree
nnoremap <C-n> :NERDTreeToggle<CR>

" Ouvrir Fzf
nnoremap <C-p> :Files<CR>
nnoremap <Leader>f :Rg<CR>
nnoremap <Leader>b :Buffers<CR>

" Naviguer entre les fenêtres avec Ctrl+h/j/k/l
nnoremap <C-h> :wincmd h<CR>
nnoremap <C-j> :wincmd j<CR>
nnoremap <C-k> :wincmd k<CR>
nnoremap <C-l> :wincmd l<CR>
