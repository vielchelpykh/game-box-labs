import styles from "./RightPanel.module.css";
import terminal from "../../images/terminal.svg";

function RightPanel() {
  return (
    <div className={styles.RightPanel}>
      <div className={styles.header}>
        <div className={styles.heading}>
          <img src={terminal} alt="terminal" />
          <h2>CONSOLE</h2>
        </div>
        <div className={styles.descriptor}>SYSTEM READY</div>
      </div>
      <div className={styles.terminal}></div>
    </div>
  );
}

export default RightPanel;
