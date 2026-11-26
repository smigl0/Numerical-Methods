#!/usr/bin/env python3
"""Simple polynomial fit - Hamzeh Khanpour"""
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

ROOT=Path(__file__).resolve().parents[2]
F=ROOT/'presentation'/'figures'
G=ROOT/'student_examples'/'plots'
F.mkdir(exist_ok=True,parents=True);G.mkdir(exist_ok=True,parents=True)
GREEN='#007145'; RED='#a61930'; NAVY='#18354b'; GRAY='#64748b'
plt.rcParams.update({'font.family':'DejaVu Sans','font.size':11,'axes.spines.top':False,'axes.spines.right':False,'axes.labelcolor':NAVY,'text.color':NAVY,'axes.edgecolor':'#cbd5e1','savefig.bbox':'tight'})
def save(fig,name):
    for d in (F,G):fig.savefig(d/name,transparent=False,pad_inches=.2)
    plt.close(fig)

x=np.array([0.,1.,2.]);y=np.array([1.,2.,2.]);xx=np.linspace(-.15,2.2,250);yy=7/6+.5*xx
fig,ax=plt.subplots(figsize=(7.3,3.7))
ax.plot(xx,yy,color=GREEN,lw=2.8,label=r'Least-squares $p(x)=7/6+x/2$')
ax.scatter(x,y,color=RED,s=78,zorder=5,label='Tabulated points')
for a,b in zip(x,y):ax.plot([a,a],[b,7/6+.5*a],ls='--',color=GRAY,lw=1.5)
ax.set(xlim=(-.17,2.25),ylim=(.65,2.45),xlabel=r'$x$',ylabel=r'$y$',title='Small teaching example: 3 points, 2 coefficients')
ax.grid(alpha=.18);ax.legend(loc='lower right',frameon=False,fontsize=9)
save(fig,'toy_fit.pdf')

fig,ax=plt.subplots(figsize=(7.3,3.2));res=7/6+.5*x-y
ax.axhline(0,color=NAVY,lw=1);ax.vlines(x,0,res,color=GREEN,lw=5);ax.scatter(x,res,color=RED,s=85,zorder=5)
ax.set(xlim=(-.4,2.4),xticks=x,ylim=(-.43,.27),xlabel='$x_i$',ylabel=r'$r_i=p(x_i)-y_i$',title=r'Residuals: $1/6$, $-1/3$, $1/6$; SSE = $1/6$');ax.grid(alpha=.2)
save(fig,'toy_residuals.pdf')

xx=np.linspace(0,3*np.pi,450);x8=np.linspace(0,3*np.pi,8)
fig,ax=plt.subplots(figsize=(7.3,3.5))
ax.plot(xx,xx*np.cos(xx),color=GREEN,lw=2.5,label=r'Underlying $y(x)=x\cos x$')
ax.scatter(x8,x8*np.cos(x8),color=RED,s=63,zorder=5,label='8 sample points (not a fitted curve)')
ax.set(xlim=(0,3*np.pi),xlabel=r'$x$',ylabel=r'$y(x)$',title='Official input function and illustrative sampling');ax.grid(alpha=.2);ax.legend(frameon=False,fontsize=9)
save(fig,'input_function.pdf')

fig,ax=plt.subplots(figsize=(7.0,3.3))
a=np.array([[1.,0.],[0.,2.],[1.,1.],[2.,0.]])
im=ax.imshow(a,cmap='Greens',vmin=0,vmax=2,aspect='auto')
for i in range(4):
  for j in range(2):ax.text(j,i,str(int(a[i,j])),ha='center',va='center',fontsize=19,color=NAVY)
ax.set(xticks=[0,1],yticks=list(range(4)),xticklabels=['j=0','j=1'],yticklabels=['i=0','i=1','i=2','i=3'],title='E04: independent 4×2 matrix; 8 entries, row-major');ax.tick_params(length=0)
save(fig,'four_by_two_matrix.pdf')

fig,ax=plt.subplots(figsize=(7.4,3.2))
s=np.array([1.,1e-8]);ax.bar(['Strong direction','Weak direction'],s,color=[GREEN,RED]);ax.set_yscale('log');ax.set(ylim=(1e-10,2),ylabel='Singular value (logarithmic)',title='Optional E06: a tiny singular value can amplify input noise');ax.grid(axis='y',alpha=.2)
save(fig,'tiny_singular_values.pdf')
print('Generated 5 PDF figures in',F)
