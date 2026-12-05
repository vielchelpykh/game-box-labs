import styles from "./LeftPanel.module.css";
import towersImg from "../../images/towers.svg";
import plusImg from "../../images/plus.svg";
import trashImg from "../../images/trash.svg";
import Towers from "./Towers";

function LeftPanel() {
  return (
    <div className={styles.leftPanel}>
      <div className={styles.header}>
        <div className={styles.headerTitle}>
          <img src={towersImg} alt="tower" />
          <h2>TOWERS</h2>
        </div>
        <span className={styles.headerNumberOfTowers}>03</span>
      </div>
      <Towers />
      <div className={styles.buttons}>
        <button type="button" className={styles.createButton}>
          <img src={plusImg} alt="create new tower" />
          <span>Create Tower</span>
        </button>
        <button type="button" className={styles.deleteButton}>
          <img src={trashImg} alt="delete all towers" />
          <span>Delete All Towers</span>
        </button>
      </div>
    </div>
  );
}

export default LeftPanel;
